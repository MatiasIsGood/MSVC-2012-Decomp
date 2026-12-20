#include "storage.h"
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

extern const BitWord BIT_clear_masks[];

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
struct tagFBVNEXTPOS {
    BitWord *word;
    BitWord remaining;
    unsigned index;
    tagBV *vector;
};
#pragma pack(pop)

extern __declspec(thread) tagSBV *tls_b9b4;
extern __declspec(thread) BitWord tls_b9b8;

static __forceinline unsigned long nextSetPos(BitWord bits)
{
    unsigned long word = (unsigned long)bits;
    unsigned long base;
    if (word) {
        base = 0;
    } else {
        word = (unsigned long)(bits >> 32);
        base = 32;
    }
    unsigned long bit;
    if (_BitScanForward(&bit, word))
        return bit + base;
    return ~0UL;
}

// @ 0x100d8c80 open 76% regalloc: pos moves to esi at entry instead of staying in edx through the scan.
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        pos->remaining = pos->node ? pos->node->bits : 0;
    }
    while (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long bit = nextSetPos(pos->remaining);
    bit += pos->node->firstBit;
    pos->remaining &= BIT_clear_masks[bit & 63];
    return bit;
}

// @ 0x100e28f0 open 63% regalloc: the TLS array and index stay live across both paths, adding an ebx save.
unsigned long SbvNext(tagBV *bv)
{
    if (bv) {
        tls_b9b4 = bv->head;
        if (tls_b9b4)
            tls_b9b8 = tls_b9b4->bits;
        else
            tls_b9b8 = 0;
    }
    while (!tls_b9b8) {
        if (!tls_b9b4)
            return ~0UL;
        tls_b9b4 = tls_b9b4->next;
        if (!tls_b9b4)
            return ~0UL;
        tls_b9b8 = tls_b9b4->bits;
    }
    unsigned long bit = nextSetPos(tls_b9b8);
    if (bit != ~0UL) {
        bit += tls_b9b4->firstBit;
        tls_b9b8 &= BIT_clear_masks[bit & 63];
    }
    return bit;
}

// @ 0x10084510 open 91% schedule: index reset follows both word stores; the low half is loaded before its zero test.
unsigned long FbvNextEx(tagBV *bv, tagFBVNEXTPOS *pos)
{
    if (bv) {
        pos->vector = bv;
        pos->word = bv->words;
        pos->remaining = *pos->word;
        pos->index = 0;
    }
    if (!pos->remaining) {
        unsigned count = pos->vector->bitCount;
        do {
            if (++pos->index * 64 >= count)
                return ~0UL;
            pos->remaining = *++pos->word;
        } while (!pos->remaining);
    }
    unsigned long bit = nextSetPos(pos->remaining);
    if (bit == ~0UL)
        return ~0UL;
    bit += pos->index * 64;
    if (bit >= pos->vector->bitCount)
        return ~0UL;
    BitWord mask = BIT_clear_masks[bit & 63];
    pos->remaining &= mask;
    return bit;
}
