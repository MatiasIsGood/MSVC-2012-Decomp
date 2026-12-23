// @ 0x10104da0 open 65% other: the 2012 source adds the WrnLookforCrossPtrSuccessPath slow path (fresh BVs and out-of-line SbvSetBit/SbvClrBit over the chain) which is only partly reconstructed, and the bit-vector node walk is not shaped as the original's
// WrnUninitGenKillSrcDataAddr from warn.obj (also in the 2005 compiler, warn.c 10bf8660):
// the address of a sym is taken: every member of its chain becomes defined (into defs,
// out of uses), and the tuple is flagged. The 2012 build also calls WrnLookforCrossPtrSuccessPath
// and has a slow path that uses the out-of-line SbvSetBit/SbvClrBit.
#include "tuple.h"

struct tagSYM {
    char field_0[0xc];
    tagSYM *base;                              // 0xc
    tagSYM *equivNext;                         // 0x10
    char field_14[0x24];
    unsigned long key;                         // 0x38
};
struct tagBVNODE {
    unsigned long base;                        // 0
    unsigned __int64 bits;                     // 4
    tagBVNODE *next;                           // 0xc
};
struct tagBV {
    tagBVNODE *head;                           // 0
};
extern unsigned __int64 BIT_masks[];
extern unsigned __int64 BIT_clear_masks[];
tagBVNODE *SbvAlloc(tagBV *);
void SbvFreeNode(tagBVNODE *, tagBV *);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvClrBit(tagBV *, unsigned long);
int __fastcall WrnLookforCrossPtrSuccessPath(Tuple *, int *);

// SbvSetBit with SbvGetOrAddNode inlined (SbvAlloc stays a call), as in bitvect.h.
__forceinline void SbvSetBitInl(unsigned n, tagBV *v)
{
    unsigned base = n & ~63u;
    tagBVNODE **pp = &v->head;
    tagBVNODE *p = *pp;
    while (p && p->base < base) {
        pp = &p->next;
        p = *pp;
    }
    if (!p || p->base != base) {
        p = SbvAlloc(v);
        p->base = base;
        p->next = *pp;
        *pp = p;
    }
    p->bits |= BIT_masks[n & 63];
}

// SbvClrBit inlined (SbvFreeNode stays a call), as in bitvect.h.
__forceinline void SbvClrBitInl(tagBV *v, unsigned n)
{
    tagBVNODE *p;
    unsigned base = n & ~63u;
    for (p = v->head; p; p = p->next) {
        if (p->base >= base) {
            if (p->base == base) {
                p->bits &= BIT_clear_masks[n & 63];
                if (p->bits == 0)
                    SbvFreeNode(p, v);
            }
            break;
        }
    }
}

void __fastcall WrnUninitGenKillSrcDataAddr(Tuple *t, Tuple *leaf, tagBV *defs, tagBV *uses)
{
    tagSYM *s = leaf->sym;
    tagSYM *m;
    int local;

    if (s->key != 0) {
        if (WrnLookforCrossPtrSuccessPath(t, &local)) {
            for (m = s->base; m != 0; m = m->equivNext) {
                SbvSetBit(defs, m->key);
                SbvClrBit(uses, m->key);
            }
        }
        for (m = s->base; m != 0; m = m->equivNext) {
            unsigned long idx = m->key;
            SbvSetBitInl(idx, defs);
            SbvClrBitInl(uses, idx);
        }
        ((unsigned char *)&t->field_24)[1] |= 2;
    }
}
