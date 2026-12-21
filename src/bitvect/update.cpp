#include "storage.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

tagSBV *SbvGetOrAddNode(tagBV *, unsigned long);
tagSBV *SbvGetNode(tagBV *, unsigned long);
void SbvFreeNode(tagBV *, tagSBV *);

// @ 0x10055410 open 82% schedule: the two old halves spill before the mask loads and the epilogue uses two stack words
unsigned char SbvTestAndSetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNode(bv, bit);
    BitWord old = node->bits;
    _ReadWriteBarrier();
    BitWord mask = BIT_masks[bit & 63];
    node->bits = old | mask;
    if (old & mask)
        return 1;
    return 0;
}

// @ 0x10180940 forced 0,1,3,5,6,4,2
unsigned char SbvTestAndClrBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetNode(bv, bit);
    if (!node)
        return 0;
    BitWord old = node->bits;
    BitWord mask = BIT_masks[bit & 63];
    node->bits = old & ~mask;
    if (!node->bits)
        SbvFreeNode(bv, node);
    if (old & mask)
        return 1;
    return 0;
}

// @ 0x1006f260 forced 0,2,4,5,6,3,1
void FbvSetAll(tagBV *bv, unsigned long bits)
{
    BitWord *word = bv->words;
    unsigned long last = ((bits + 63) >> 6) - 1;
    unsigned long i;
    for (i = 0; i < last; ++i)
        *word++ = ~BitWord(0);
    unsigned long start = i << 6;
    unsigned long remaining = bits - start;
    if (remaining == 64)
        *word = ~BitWord(0);
    else
        for (unsigned long j = 0; j < remaining; ++j)
            *word |= BIT_masks[(start + j) & 63];
}
