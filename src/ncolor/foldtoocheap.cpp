// build: ltcg
// Fold a rematerializable definition into every use, then discard its lifetime.
#include "tuple.h"
#include <string.h>
#include <limits.h>

struct tagSYM {
    char pad[0xc];
    tagSYM *home;                       // 0xc
    char pad2[0x28];
    unsigned candidate;                 // 0x38
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                        // 0x4
    char pad_8[0xc];
    tagNCOLTUPNUMLIST *defs;            // 0x14
    tagNCOLTUPNUMLIST *uses;            // 0x18
    tagNCOLTUPNUMLIST *appearances;     // 0x1c
    char pad_20[0x24];
    unsigned end;                       // 0x44
    char pad_48[0x14];
};

struct AllocatorTls {
    char pad[0xdd08];
    unsigned char mode;                 // 0xdd08
    char pad2[0x1937];
    tagNCOLLIFETIME *candidates;        // 0xf640
    char pad3[0x10];
    Tuple **tuples;                     // 0xf654
};
__declspec(thread) AllocatorTls tls_0;

int NColMdIsFoldableDef(Tuple *);
int NColCanRecalc(tagNCOLLIFETIME *, unsigned);
int NColMdNoFoldBenefit(Tuple *, Tuple *, tagSYM *, unsigned char);
Tuple *NColFindAppearOnList(Tuple *, tagSYM *);
void NColMdFoldDef(Tuple *, Tuple *, Tuple *);
void NColInsertInNumList(tagNCOLTUPNUMLIST **, unsigned);
void NColUpdateLiveness(tagNCOLLIFETIME *, tagNCOLLIFETIME *, int);
void NColRemoveUse(tagNCOLLIFETIME *, unsigned);
void NColTupRemove(Tuple *, unsigned, int);

static __forceinline tagNCOLLIFETIME *LifetimeOf(Tuple *reg)
{
    return &tls_0.candidates[reg->sym->home->candidate];
}

// @ 0x10066040 open 92% frame: missing stack realignment, dead cost sum and different live ranges across use and definition loops
void NColFoldTooCheap(unsigned count)
{
    for (unsigned i = 1; i <= count; ++i) {
        tagNCOLLIFETIME *life = &tls_0.candidates[i];
        tagNCOLTUPNUMLIST *d = life->defs;
        if (!d)
            continue;

        unsigned position = d->position;
        Tuple *def = tls_0.tuples[position];
        if (!NColMdIsFoldableDef(def))
            continue;
        for (d = d->next; d; d = d->next) {
            if (Tuple::CmpInstrs(def, tls_0.tuples[d->position]))
                break;
        }
        if (d || !NColCanRecalc(life, position))
            continue;

        unsigned regs = 0;
        Tuple *src;
        for (src = def->src; src; src = src->next) {
            if (src->kind == KIND_REG)
                ++regs;
            else if (src->kind == 6)
                break;
        }
        if (src)
            continue;
        if (regs < 1)
            continue;

        // The running sum is accumulated, but only the sentinel vetoes folding.
        tagSYM *sym = life->sym;
        unsigned cost = 0;
        tagNCOLTUPNUMLIST *u;
        for (u = life->uses; u; u = u->next) {
            Tuple *use = tls_0.tuples[u->position];
            int delta = NColMdNoFoldBenefit(use, def, sym, tls_0.mode);
            if (delta == INT_MAX)
                break;
            cost += delta;
        }
        if (u)
            continue;

        for (u = life->uses; u; u = u->next) {
            unsigned point = u->position;
            Tuple *use = tls_0.tuples[point];
            NColMdFoldDef(use, NColFindAppearOnList(use->src, sym), def);
            for (src = def->src; src; src = src->next) {
                if (src->kind == KIND_REG) {
                    tagNCOLLIFETIME *dep = LifetimeOf(src);
                    NColInsertInNumList(&dep->uses, point);
                    NColInsertInNumList(&dep->appearances, point);
                    if (point > dep->end)
                        dep->end = point;
                }
            }
        }

        for (src = def->src; src; src = src->next) {
            if (src->kind == KIND_REG)
                NColUpdateLiveness(LifetimeOf(src), life, --regs != 0);
        }
        for (d = life->defs; d; d = d->next) {
            unsigned point = d->position;
            Tuple *t = tls_0.tuples[point];
            for (src = t->src; src; src = src->next) {
                if (src->kind == KIND_REG)
                    NColRemoveUse(LifetimeOf(src), point);
            }
            NColTupRemove(t, point, 0);
        }
        memset(life, 0, sizeof(*life));
    }
}
