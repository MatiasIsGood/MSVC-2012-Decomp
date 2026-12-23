// MscExpandRestoreLoc: move a restore location to the common post-dominator of the current ones.
#include "tuple.h"

struct tagBV {
    unsigned long long *words;  // 0x00
    int pool : 8;               // 0x04
    unsigned bitCount : 24;
};
struct tagARC;
struct tagSHRINKLOC;

struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    tagBLOCK *prev;             // 0x04
    tagARC *preds;              // 0x08
    tagARC *succs;              // 0x0c
    char field_10[4];
    tagBLOCK *dfoNext;          // 0x14
    char field_18[4];
    Tuple *first;               // 0x1c
    char field_20[4];
    unsigned long spIn;         // 0x24
    char field_28[0x74];
    tagBV *dominators;          // 0x9c
    tagBV *postDominators;      // 0xa0
    char field_a4[0x14];
    unsigned long number;       // 0xb8
};

struct tagARC {
    tagARC *next;               // 0x00
    tagARC *nextPred;           // 0x04
    tagBLOCK *source;           // 0x08
    tagBLOCK *target;           // 0x0c
};

struct tagSHRINKLOC {
    tagSHRINKLOC *next;         // 0x00
    tagBLOCK *block;            // 0x04
    int field_8;                // 0x08
    tagARC *edge;               // 0x0c
};

struct tagGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;            // 0x08
};

struct REGTEMP {
    char field_0[0x2c];
    volatile int field_2c;
    char field_30[0x64 - 0x30];
};

extern __declspec(thread) unsigned long tls_dc50;
extern __declspec(thread) REGTEMP *volatile tls_113f4;
extern const unsigned long long BIT_masks[];

void __fastcall FbvSetAll(tagBV *bv, unsigned long bits);
void __fastcall FbvAnd(tagBV *dst, tagBV *src);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);

static __forceinline unsigned long RegBit(unsigned long reg)
{
    return 1ul << (tls_113f4[reg].field_2c + (reg > 16 ? 0x10 : 0));
}
#define BIT RegBit(reg)

// @ 0x10085b30 open 72% regalloc: the original rematerializes the spIn bit at each of 6 uses (frame 0x1c); ours CSEs it (frame 0x10), plus profile block order
int __fastcall MscExpandRestoreLoc(tagFUNC *f, tagBV *tmp, tagSHRINKLOC **saves,
                                   tagSHRINKLOC **restores, int *pinned, unsigned long reg)
{
    tagSHRINKLOC *r;
    tagSHRINKLOC *p;
    tagBLOCK *b;
    int grew = 0;

    FbvSetAll(tmp, tls_dc50);
    r = restores[reg];
    for (p = r; p; p = p->next) {
        tagBLOCK *blk = p->block;
        if (!blk)
            blk = p->edge->target;
        FbvAnd(tmp, blk->postDominators);
    }
    for (b = f->graph->first->next; b; b = b->dfoNext) {
        unsigned long long *bits = tmp->words;
        unsigned long n = b->number;
        if ((bits[n >> 6] & BIT_masks[n & 0x3f]) != 0)
            break;
    }

    if (pinned[reg] == 0) {
        int cnt = 0;
        int ok = 1;
        tagARC *e;
        for (p = r; p; p = p->next) {
            tagARC *pe = p->edge;
            if (!pe) {
                pe = p->block->succs;
                if (!pe || pe->next) {
                    ok = 0;
                    break;
                }
            }
            if (pe->target != b) {
                ok = 0;
                break;
            }
            cnt++;
        }
        if (ok) {
            for (e = b->preds; e; e = e->nextPred)
                cnt--;
            if (cnt < 0) {
                Tuple *t = Tuple::FindPrevLabelOrInstr(b->first);
                if ((t->flags & TUPLE_IS_INSTR) && !Tuple::HasFallThrough(t))
                    pinned[reg] = 1;
                else {
                    for (p = r; p; p = p->next)
                        if (p->block == b->prev) {
                            pinned[reg] = 1;
                            break;
                        }
                }
            }
        }
    }

    if (pinned[reg] != 0 || (r->next == 0 && r->block != 0))
        return 0;

    tagBLOCK *blk;
    tagARC *e;
    for (p = r; p; p = p->next) {
        blk = p->edge ? p->edge->source : p->block;
        if ((blk->spIn & BIT) == 0) {
            blk->spIn |= BIT;
            grew = 1;
        } else {
            for (e = blk->succs; e; e = e->next) {
                tagBLOCK *d = e->target;
                if (d != b && (d->spIn & BIT) == 0) {
                    d->spIn |= BIT;
                    grew = 1;
                }
            }
        }
    }
    if (grew)
        return 1;

    for (b = f->graph->first->next; b; b = b->dfoNext) {
        if (FbvTestBit(tmp, b->number) && (b->spIn & BIT) == 0) {
            b->spIn |= BIT;
            return 1;
        }
    }
    return 1;
}


