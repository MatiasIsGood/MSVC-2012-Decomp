// Builds the iterated dominance frontier of the blocks in the work list.
#include <intrin.h>

struct tagBVNODE;
struct tagBV {
    tagBVNODE *head;         // 0x00
};
struct tagBVNODE {
    unsigned base;           // 0x00
    unsigned bits_lo;        // 0x04
    unsigned bits_hi;        // 0x08
    tagBVNODE *next;         // 0x0c
};
struct tagSBVITER {
    tagBVNODE *node;         // 0x00
    unsigned bits_lo;        // 0x04
    unsigned bits_hi;        // 0x08
};

struct tagBLOCK;
struct tagARC {
    tagARC *next;            // 0x00
    char pad_04[8];
    tagBLOCK *dst;           // 0x0c
};
struct tagBLOCK {
    tagBLOCK *next;          // 0x00
    char pad_04[8];
    tagARC *succs;           // 0x0c
    char pad_10[8];
    unsigned flags;          // 0x18
    char pad_1c[0x50];
    tagBV *df;               // 0x6c
    int nchild;              // 0x70
    tagBLOCK *idom;          // 0x74
    char pad_78[0x40];
    int number;              // 0xb8
};
struct SSABLKLIST {
    tagBLOCK *block;         // 0x00
    SSABLKLIST *next;        // 0x04
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char pad_00[8];
    tagFLOWGRAPH *graph;     // 0x08
};

struct ThreadState {
    tagBLOCK **ssapdl;             // tls_114d0
    char pad_04[0x18];
    tagBLOCK **ssaBlockUniv;       // tls_114ec
    SSABLKLIST **domTreeChildren;  // tls_114f0
};
extern __declspec(thread) ThreadState tls_114d0;

struct MaskPair {
    unsigned lo;
    unsigned hi;
};
extern MaskPair BIT_masks[];
extern MaskPair BIT_clear_masks[];
extern MaskPair g_100011b4[];
extern MaskPair g_100013b4[];

unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVITER *it);
tagBVNODE *__fastcall SbvAlloc();

// Inlined SbvSetBit: find or make the node for the bit's 64-bit block, then set the bit.
static __forceinline void SbvSetBitInl(tagBV *set, unsigned bit)
{
    unsigned base = bit & ~63u;
    tagBVNODE *node = set->head;
    while (node && node->base < base)
        node = node->next;
    if (!node || node->base != base) {
        tagBVNODE *fresh = SbvAlloc();
        fresh->base = base;
        fresh->next = set->head;
        set->head = fresh;
        node = fresh;
    }
    node->bits_lo |= BIT_masks[bit & 63].lo;
    node->bits_hi |= g_100013b4[bit & 63].lo;
}

// Inlined continuation of SbvNextEx: takes the next set bit out of the iterator.
static __forceinline unsigned SsaSbvNextExCont(tagSBVITER *it)
{
    unsigned bit;
    unsigned r;
    if (it->bits_lo == 0) {
        if (!it->node)
            return (unsigned)-1;
        tagBVNODE *n = it->node->next;
        it->node = n;
        if (!n)
            return (unsigned)-1;
        it->bits_lo = n->bits_lo;
        it->bits_hi = n->bits_hi;
    }
    {
        unsigned lo = it->bits_lo, hi = it->bits_hi;
        unsigned long i;
        bit = 0;
        if (lo == 0) {
            bit = 32;
            lo = hi;
        }
        if (!_BitScanForward(&i, lo))
            return (unsigned)-1;
        bit += i;
    }
    r = it->node->base + bit;
    it->bits_lo &= BIT_clear_masks[r & 63].lo;
    it->bits_hi &= g_100011b4[r & 63].lo;
    return r;
}

// @ 0x1017b3a0 open 72%
void __fastcall SsaConstructIDF(tagFUNC *f, int n)
{
    ThreadState *state = &tls_114d0;
    tagBLOCK **work = state->ssapdl;
    for (int i = 0; i < n; i++) {
        tagBLOCK *b = work[i];
        for (tagARC *e = b->succs; e; e = e->next) {
            if (e->dst->idom != b && b->df != 0)
                SbvSetBitInl(b->df, e->dst->number);
        }
        for (SSABLKLIST *c = state->domTreeChildren[b->number]; c != 0 && c->block != 0; c = c->next) {
            tagSBVITER it;
            for (unsigned bit = SbvNextEx(c->block->df, &it); bit != (unsigned)-1;
                 bit = SsaSbvNextExCont(&it)) {
                tagBLOCK *w = state->ssaBlockUniv[bit];
                if (w->idom != b && b->df != 0)
                    SbvSetBitInl(b->df, w->number);
            }
        }
        tagBLOCK *parent = b->idom;
        if (parent != 0 && (parent->flags & 1) != 0 && parent->nchild != 0) {
            parent->nchild--;
            if (b->idom->nchild == 0) {
                b->idom->flags &= ~1u;
                work[n] = b->idom;
                n++;
            }
        }
    }
}

