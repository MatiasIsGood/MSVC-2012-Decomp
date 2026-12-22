#include "storage.h"
#include <intrin.h>
#include "accessors.h"

CHECKED_READ(head)
CHECKED_READ(firstBit)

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

union ScanWord {
    BitWord bits;
    struct { unsigned long low, high; } halves;
};
#pragma pack(push, 4)
struct ThreadState {
    char pad_0[0xb9b4];
    tagSBV *node;
    ScanWord remaining;
};
#pragma pack(pop)
extern __declspec(thread) ThreadState tls_0;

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

// A new scan or one advance loads a single node. On an empty word
// the bit scan returns the sentinel without adding a node base.
// @ 0x100d8c80 open 82% regalloc: edx holds the cursor, but esi is saved at entry and eax accumulates the bit index
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->remaining = pos->node->bits;
        else
            pos->remaining = 0;
    } else if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    ScanWord bits;
    bits.bits = pos->remaining;
    unsigned long high = bits.halves.high;
    unsigned long low = bits.halves.low;
    unsigned long word, base;
    if (low) {
        word = low;
        base = 0;
    } else {
        word = high;
        base = 32;
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    unsigned long index = pos->node->firstBit + (bit + base);
    ScanWord keep;
    keep.bits = BIT_clear_masks[index & 63];
    bits.halves.low = keep.halves.low & low;
    bits.halves.high = keep.halves.high & high;
    pos->remaining = bits.bits;
    return index;
}

// Read the upper half only if the lower one is zero.
// @ 0x100e28f0 open 85% regalloc: the initial head loads into ecx before the TLS base, with different continuation block order
unsigned long SbvNext(tagBV *bv)
{
    if (bv) {
        tls_0.node = Read_head(bv);
        if (tls_0.node)
            tls_0.remaining.bits = tls_0.node->bits;
        else
            tls_0.remaining.bits = 0;
    } else if (!tls_0.remaining.bits) {
        if (!tls_0.node)
            return ~0UL;
        tls_0.node = tls_0.node->next;
        if (!tls_0.node)
            return ~0UL;
        tls_0.remaining.bits = tls_0.node->bits;
    }
    unsigned long word = tls_0.remaining.halves.low;
    unsigned long bit = 0;
    if (!word) {
        word = tls_0.remaining.halves.high;
        bit = 32;
    }
    unsigned long offset;
    if (_BitScanForward(&offset, word))
        bit += offset;
    else
        bit = ~0UL;
    if (bit != ~0UL) {
        bit += Read_firstBit(tls_0.node);
        tls_0.remaining.bits &= BIT_clear_masks[bit & 63];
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
