#include "storage.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline unsigned countHalf(unsigned x)
{
    x = (x & 0x55555555) + ((x >> 1) & 0x55555555);
    x = (x & 0x33333333) + ((x >> 2) & 0x33333333);
    x = (x & 0x0f0f0f0f) + ((x >> 4) & 0x0f0f0f0f);
    x = (x & 0x00ff00ff) + ((x >> 8) & 0x00ff00ff);
    return (x & 0xffff) + (x >> 16);
}

static __forceinline unsigned countWord(BitWord bits)
{
    unsigned low = (unsigned)bits;
    unsigned high = (unsigned)(bits >> 32);
    return countHalf(low) + countHalf(high);
}

// @ 0x10180ea0 open 100% schedule: the high word stays live but the compiler interleaves the two half sums
unsigned long SbvCount(tagBV *bv)
{
    unsigned long count = 0;
    for (tagSBV *node = bv->head; node; node = node->next) {
        BitWord bits = node->bits;
        _ReadWriteBarrier();
        count += countWord(bits);
    }
    return count;
}

// @ 0x10179f80 open 100% regalloc: the word pointer starts in eax rather than ecx and the partial counts use different registers.
unsigned long FbvCount(tagBV *bv)
{
    unsigned long count = 0;
    unsigned n = (bv->bitCount + 63) >> 6;
    BitWord *word = bv->words;
    for (; n; --n)
        count += countWord(*word++);
    return count;
}
