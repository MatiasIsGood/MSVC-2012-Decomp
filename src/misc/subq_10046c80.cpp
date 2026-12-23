// @ 0x10046c80 open 84% regalloc: original spills more values and caches the TLS base differently
#include "tuple.h"
#include <string.h>

struct tagFUNC;
struct tagBV;
struct tagARC {
    tagARC *next, *nextPred;
    tagBLOCK *source, *target;
};
struct tagBLOCK {
    tagBLOCK *prev, *next;
    tagARC *incoming, *outgoing;
    char field_10[0xc];
    Tuple *first;                        // 0x1c
    Tuple *last;                         // 0x20
    unsigned spIn;                       // 0x24
    char field_28[0x74];
    tagBV *dominators;                   // 0x9c
    char field_a0[0x18];
    unsigned long number;                // 0xb8
};
struct tagSHRINKLOC {
    tagSHRINKLOC *next;
    tagBLOCK *block;
    int field_8;
    tagARC *arc;
};
struct RegEntry {
    char field_0[0x2c];
    int bit;                             // 0x2c
    char field_30[0x34];
};

extern const unsigned long RegAttrib[];
tagBLOCK *MscCreateAirlock(tagFUNC *, tagBLOCK *);
int Dominates(tagSHRINKLOC *, tagSHRINKLOC *);
void FgRedirectTransfer(tagFUNC *, tagARC *, tagBLOCK *);
void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
Tuple *FgMakeGoto(Tuple *, Tuple *);
extern __declspec(thread) RegEntry *tls_113ec;
extern __declspec(thread) RegEntry *tls_113f4;

// The bit of a register in a block's spIn set: the register's own bit, plus 16 for
// the vector registers above the first 16.
static __forceinline unsigned RegBit(unsigned reg, RegEntry *entry)
{
    return entry[reg].bit + (reg > 0x10 ? 0x10 : 0);
}

// Give each restore-edge group its own airlock block, ordered by dominance.
void __fastcall MscSWPrepRestoreAirlocks(tagFUNC *f, int *pinned, tagSHRINKLOC **saves,
                                        tagSHRINKLOC **restores)
{
    int used[0xa1];
    int order[0xa0];
    int cnt = 0;
    unsigned reg;
    int i, j;
    tagSHRINKLOC *p;

    memset(used, 0, sizeof(used));
    for (reg = 1; reg <= 0x9f; reg++) {
        if (reg == 0x10)
            reg = 0x90;
        p = restores[reg];
        if ((RegAttrib[reg] & 3) == 1 && p != 0 && (pinned[reg] != 0 || p->block == 0)) {
            used[reg] = 1;
            do {
                if (p->arc == 0)
                    p->arc = p->block->outgoing;
                ((tagBLOCK *)p->arc->source)->spIn |= 1u << RegBit(reg, tls_113ec);
                p = p->next;
            } while (p != 0);
        }
    }
    for (reg = 1; reg <= 0x9f; reg++) {
        if (reg == 0x10)
            reg = 0x90;
        if ((RegAttrib[reg] & 3) == 1 && used[reg] != 0)
            order[cnt++] = reg;
    }
    // Selection sort by the dominance of the save blocks.
    for (i = 0; i < cnt - 1; i++) {
        int best = order[i];
        int bi = i;
        for (j = i + 1; j < cnt; j++)
            if (Dominates(saves[order[j]], saves[best])) {
                best = order[j];
                bi = j;
            }
        if (best != order[i]) {
            order[bi] = order[i];
            order[i] = best;
        }
    }
    for (i = 0; i < cnt; i++) {
        tagBLOCK *dst;
        tagBLOCK *prev;
        tagBLOCK *nb = 0;
        p = restores[order[i]];
        dst = p->arc->target;
        prev = dst->next;
        if (prev->number == -1) {
            for (j = i - 1; j >= 0; j--)
                if (Dominates(saves[order[j]], saves[order[i]])) {
                    nb = MscCreateAirlock(f, saves[order[j]]->block);
                    break;
                }
        } else {
            Tuple *last = prev->last->prev;
            if ((last->flags & TUPLE_IS_INSTR) && !Tuple::HasFallThrough(last))
                nb = MscCreateAirlock(f, dst);
            else
                FgMakeGoto(dst->first->next, last->next);
        }
        if (nb == 0)
            nb = MscCreateAirlock(f, dst);
        restores[order[i]]->block = nb;
        nb->spIn |= (p->arc->source->spIn & nb->outgoing->target->spIn) |
                    (1u << RegBit(order[i], tls_113f4));
    }
    for (i = 0; i < cnt; i++) {
        tagBLOCK *nb;
        p = restores[order[i]];
        nb = p->block;
        for (; p != 0; p = p->next) {
            tagARC *e = p->arc;
            if (e->target != nb) {
                FgRedirectTransfer(f, e, nb);
                FgChangeSink(e, nb, f);
            }
        }
        restores[order[i]]->arc = 0;
        restores[order[i]]->next = 0;
    }
}
