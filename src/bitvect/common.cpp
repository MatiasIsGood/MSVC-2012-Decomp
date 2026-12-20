// build: ltcg
#include "storage.h"
#include <intrin.h>
#pragma intrinsic(_BitScanForward)
extern const BitWord BIT_clear_masks[];
tagSBV *SbvFindNode(tagBV *, tagSBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);

// The linked caller keeps the high half in edx across this call (see sets.cpp).
__declspec(noinline) unsigned long BvGetNextSetPos(BitWord bits)
{
    unsigned long word = (unsigned long)bits;
    unsigned long base;
    if (word) {
        base = 0;
    } else {
        word = (unsigned long)(bits >> 32);
        base = 32;
    }
    unsigned long pos;
    if (_BitScanForward(&pos, word))
        return pos + base;
    return ~0UL;
}

// @ 0x10053b90 forced 0,2,13,3,4,5,6,7,8,15,17,18,11,12,14,16,9,10,1; reg other edx; speed off
unsigned long SbvFirstBitCommon(tagBV *a, tagBV *b)
{
    tagSBV *other = 0;
    if (!b->head)
        return ~0UL;
    for (tagSBV *node = a->head; node; node = node->next) {
        BitWord bits = node->bits;
        other = SbvFindNode(b, other, node->firstBit);
        if (!other || !(other->bits & bits))
            continue;
        while (bits) {
            unsigned long bit = BvGetNextSetPos(bits);
            if (bit != ~0UL) {
                bit += node->firstBit;
                bits &= BIT_clear_masks[bit & 63];
            }
            if (SbvTestBit(b, bit))
                return bit;
        }
    }
    return ~0UL;
}
