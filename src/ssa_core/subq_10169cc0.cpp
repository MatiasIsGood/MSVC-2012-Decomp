// @ 0x10169cc0 open 54% regalloc: the SBVITER 8-byte member forces the original's `and esp,-8` frame and the iterator continuation is inlined there (bsf + BIT_clear_masks) while ours is an approximate local helper; the 2012 signature takes tagOPTRENAME* (bit index at +0xc) instead of 2005's (kind, block, n) and the extra virtual-register block (BvAllocPbv/SbvSetBit at 0x1016a15f) is not reconstructed.
// ssa_core.obj: propagate a variable's phi/rho sites along the dominance frontier.
// build: /O2
#include "tuple.h"

struct tagOPTRENAME {
    int field_0;
    int field_4;
    int field_8;
    int field_c;              // the variable's bit index
};

struct tagBLOCK {
    char field_0[0x6c];
    void *df;                 // 0x6c dominance frontier (SBV)
    char field_70[0x14];
    void *phiCode;            // 0x84
    void *phiAliased;         // 0x88
    void *phiAliasedHsh;      // 0x8c
    void *phiMachOps;         // 0x90
    char field_94[0x24];
    unsigned number;          // 0xb8
    char field_bc[0xc];
    unsigned phiMark;         // 0xc8
};

struct SBVNODE {
    unsigned base;            // 0x00
    unsigned bitsLo;          // 0x04
    unsigned bitsHi;          // 0x08
    SBVNODE *next;            // 0x0c
};

struct SBV {
    SBVNODE *head;            // 0x00
    unsigned char pool;       // 0x04
};

struct SBVITER {
    SBVNODE *node;
    unsigned lo, hi;
};

struct SSABLKLIST {
    tagBLOCK *block;          // 0x00
    SSABLKLIST *next;         // 0x04
};

extern unsigned BIT_masks[64][2];
extern unsigned BIT_clear_masks[64][2];
extern tagBLOCK *ssaBlockUniv[];      // thread-local
extern unsigned SsaOptPhiCnt;         // thread-local
extern void *tls_11464, *tls_11468;

void *__fastcall BvAllocPbv(int);
void __fastcall SbvSetBit(void *, unsigned);
void *getmem(unsigned, unsigned);

__forceinline unsigned SsaNextBit(SBVITER *it)
{
    unsigned bits = it->lo;
    int add = 0;
    if (!bits) {
        bits = it->hi;
        add = 32;
        if (!bits) {
            do {
                it->node = it->node ? it->node->next : 0;
                if (!it->node)
                    return (unsigned)-1;
                it->lo = it->node->bitsLo;
                it->hi = it->node->bitsHi;
            } while ((it->lo | it->hi) == 0);
            bits = it->lo;
            add = 0;
            if (!bits) {
                bits = it->hi;
                add = 32;
            }
        }
    }
    unsigned bit = 0;
    while (!(bits & (1u << bit)))
        bit++;
    unsigned r = it->node->base + add + bit;
    unsigned k = r & 63;
    it->lo &= BIT_clear_masks[k][0];
    it->hi &= BIT_clear_masks[k][1];
    return r;
}

__forceinline void SbvSetBitInl(unsigned n, SBV *set)
{
    unsigned base = n & ~63u;
    unsigned k = n & 63;
    SBVNODE *p = set->head;
    SBVNODE **link = &set->head;
    while (p && p->base < base) {
        link = &p->next;
        p = p->next;
    }
    if (!p || p->base != base) {
        SBVNODE *node = (SBVNODE *)*(void **)((char *)&tls_11464 + (set->pool & 0x1f) * 4);
        if (node)
            *(void **)((char *)&tls_11464 + (set->pool & 0x1f) * 4) = node->next;
        else
            node = (SBVNODE *)getmem(0x17, 0x10);
        node->next = 0;
        node->bitsLo = 0;
        node->bitsHi = 0;
        node->base = base;
        node->next = p;
        *link = node;
        p = node;
    }
    p->bitsLo |= BIT_masks[k][0];
    p->bitsHi |= BIT_masks[k][1];
}

void __fastcall SsaInsertVirtualDominanceFrontier(tagOPTRENAME *rn, tagBLOCK *b, int kind)
{
    SSABLKLIST *cur = 0;
    SSABLKLIST *nxt = 0;
    tagBLOCK *x = b;
    unsigned n = rn->field_c;

    for (;;) {
        if (x->df != 0) {
            SBVITER it;
            SBV *v = (SBV *)x->df;
            it.node = v->head;
            it.lo = it.node ? it.node->bitsLo : 0;
            it.hi = it.node ? it.node->bitsHi : 0;
            for (unsigned bit = SsaNextBit(&it); bit != (unsigned)-1; bit = SsaNextBit(&it)) {
                tagBLOCK *y = ssaBlockUniv[bit];
                SBV *set;
                unsigned base = n & ~63u;
                SBVNODE *p;
                int already = 0;

                if (kind == 1)
                    set = (SBV *)y->phiAliasedHsh;
                else if (kind == 2)
                    set = (SBV *)y->phiAliased;
                else if (kind == 4)
                    set = (SBV *)y->phiCode;
                else
                    set = (SBV *)y->phiMachOps;
                if (set == 0) {
                    set = (SBV *)getmem(0x17, 8);
                    set->head = 0;
                    set->pool = 0x17;
                    if (kind == 1)
                        y->phiAliasedHsh = set;
                    else if (kind == 2)
                        y->phiAliased = set;
                    else if (kind == 4)
                        y->phiCode = set;
                    else
                        y->phiMachOps = set;
                }
                for (p = set->head; p; p = p->next) {
                    if (p->base >= base) {
                        if (p->base == base &&
                            (((p->bitsLo & BIT_masks[n & 63][0]) | (p->bitsHi & BIT_masks[n & 63][1])) != 0))
                            already = 1;
                        break;
                    }
                }
                if (already)
                    continue;
                SbvSetBitInl(n, set);
                SsaOptPhiCnt++;
                if (y->phiMark != (((unsigned)b->number | (n << 14)) * 4 | (unsigned)kind)) {
                    SSABLKLIST *node = (SSABLKLIST *)getmem(0x18, 12);
                    node->block = y;
                    node->next = nxt;
                    y->phiMark = ((unsigned)b->number | (n << 14)) * 4 | (unsigned)kind;
                    nxt = node;
                }
            }
        }
        if (cur == 0 || (cur = cur->next) == 0) {
            if (nxt != 0) {
                x = nxt->block;
                cur = nxt;
                nxt = 0;
            }
            if (cur == 0)
                return;
        } else
            x = cur->block;
    }
}
