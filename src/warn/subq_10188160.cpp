// @ 0x10188160 open 91%
// PropagateSetsForwards from warn.obj: forward pass, per block 0x38 = in, 0x3c = out,
// iterated to a fixed point. Logic from the 2005 reference source (c2/warn.c), offsets from the listing.
#include "pool.h"

struct tagSBV { unsigned field_0; char field_4; };
struct tagBLOCK;
struct tagNATURALLOOP;

struct ARC {
    char field_0[4];
    ARC *next_pred;                 // 0x04
    tagBLOCK *src;                  // 0x08
    tagBLOCK *field_c;              // 0x0c
    unsigned char f10;              // 0x10
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char field_4[4];
    ARC *preds;                     // 0x08
    char field_c[0x20];
    tagSBV *def;                    // 0x2c
    char field_30[8];
    tagSBV *fin;                    // 0x38
    tagSBV *fout;                   // 0x3c
    char field_40[8];
    tagSBV *bin;                    // 0x48
    char field_4c[0x64];
    tagNATURALLOOP *lploop;          // 0xb0
};

struct tagNATURALLOOP {
    char field_0[0xc];
    struct { tagBLOCK *block; } *blocks;  // 0x0c
    char field_10[4];
    tagBLOCK *latch;                // 0x14
};

tagSBV *BvAllocPbv(unsigned);

void SbvCopy(tagSBV *, tagSBV *);
void SbvOr(tagSBV *, tagSBV *);
void SbvAnd(tagSBV *, tagSBV *);
char SbvCmp(tagSBV *, tagSBV *);
void SbvFreeList(tagSBV *);
void SbvFree(tagSBV *);
int LpIsParentLoop(tagNATURALLOOP *, tagNATURALLOOP *);

static __forceinline tagSBV *SbvCreateInl(unsigned n)
{
    tagSBV *p = BvAllocPbv(n);
    p->field_4 = (char)n;
    return p;
}

void __fastcall PropagateSetsForwards(tagBLOCK *first, int x)
{
    tagBLOCK *b;
    tagSBV *tmp;
    int changed;

    for (b = first; b != 0; b = b->next) {
        tagSBV *o = SbvCreateInl(9);
        tagSBV *c;
        b->fin = o;
        c = SbvCreateInl(b->def->field_4);
        SbvCopy(c, b->def);
        b->fout = c;
    }
    tmp = SbvCreateInl(9);
    do {
        changed = 0;
        for (b = first->next; b != 0; b = b->next) {
            ARC *a;
            SbvFreeList(tmp);
            for (a = b->preds; a != 0; a = a->next_pred) {
                tagBLOCK *src;
                if (!(a->f10 & 1))
                    continue;
                src = a->src;
                if (b->lploop != 0 && b->lploop->blocks->block == b && src->lploop != 0
                    && src->lploop == b->lploop)
                    continue;
                if (src->lploop != 0) {
                    if (LpIsParentLoop(a->field_c->lploop, src->lploop) == 0)
                        SbvOr(tmp, src->lploop->latch->fout);
                }
                SbvOr(tmp, src->fout);
            }
            SbvAnd(tmp, b->bin);
            if (SbvCmp(b->fin, tmp) == 0) {
                SbvCopy(b->fin, tmp);
                SbvCopy(b->fout, tmp);
                SbvOr(b->fout, b->def);
                changed = 1;
            }
        }
    } while (changed);
    SbvFree(tmp);
}
