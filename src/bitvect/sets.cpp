#include <intrin.h>
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];
enum tagMEMPOOL : int;
char *getmem(unsigned, unsigned);

// Sparse words start immediately after the 32-bit bit position.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union { BitWord *words; tagSBV *head; };
    int pool : 8;
    unsigned bitCount : 24;
};
void SbvFreeNode(tagBV *, tagSBV *);

// @ 0x10053e60 forced 0,1,3,4,6,2,5
unsigned long BvGetNextSetPos(BitWord bits)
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

// @ 0x10070dc0 exact
tagBV *FbvInit(tagBV *bv, tagMEMPOOL pool, unsigned long bits)
{
    bv->bitCount = bits;
    bv->words = (BitWord *)getmem(pool, ((bits + 63) >> 6) * sizeof(BitWord));
    bv->pool = pool;
    return bv;
}

// @ 0x100c91d0 exact
void FbvZeroAll(tagBV *bv)
{
    unsigned count = (bv->bitCount + 63) >> 6;
    BitWord *word = bv->words;
    while (count--)
        *word++ = 0;
}

// @ 0x1006f710 forced reg out ebx; reg left esi; reg right edi; reg count edx
void FbvAnd2to1(tagBV *dst, tagBV *a, tagBV *b)
{
    BitWord *out = dst->words;
    BitWord *left = a->words;
    BitWord *right = b->words;
    unsigned count = (dst->bitCount + 63) >> 6;
    do {
        *out = *left & *right;
        ++left;
        ++right;
        ++out;
    } while (--count);
}

// @ 0x1006f210 forced 0,2,3,4,5,6,7,9,10,11,8,1
unsigned char FbvCmp(tagBV *a, tagBV *b)
{
    if (a->bitCount != b->bitCount)
        return 0;
    unsigned count = (a->bitCount + 63) >> 6;
    BitWord *right = b->words;
    BitWord *left = a->words;
    for (unsigned i = 0; i < count; ++left, ++right, ++i)
        if (*left != *right)
            return 0;
    return 1;
}

// @ 0x1018ac40 open regalloc: the build spills the mask and keeps the old word live, while the original reloads the word
unsigned char FbvTestAndSetBit(tagBV *bv, unsigned long bit)
{
    BitWord *words = bv->words;
    unsigned index = bit >> 6;
    BitWord mask = BIT_masks[bit & 63];
    int wasSet = (mask & words[index]) != 0;
    words[index] |= mask;
    return (unsigned char)wasSet;
}

// @ 0x100d6b00 forced 0,6,7,1,2,3,4,5,9,10,8
unsigned char SbvCmp(tagBV *a, tagBV *b)
{
    tagSBV *right = b->head;
    for (tagSBV *left = a->head; left; left = left->next) {
        if (!right || left->firstBit != right->firstBit || left->bits != right->bits)
            return 0;
        right = right->next;
    }
    return right == 0;
}

// @ 0x10053c90 forced 0,2,3,6,7,4,8,9,5,1
tagSBV *SbvFindNode(tagBV *bv, tagSBV *node, unsigned long first)
{
    if (first < bv->head->firstBit)
        return 0;
    if (!node)
        node = bv->head;
    for (; node; node = node->next)
        if (node->firstBit == first)
            return node;
    return 0;
}

// @ 0x10053c40 forced 0,1,2,4,5,6,9,10,13,15,3,11,14,7,8,12; inline ?SbvFindNode@@YIPAUtagSBV@@PAUtagBV@@PAU1@K@Z yes; swap 8
unsigned char SbvAnyCommon(tagBV *a, tagBV *b)
{
    tagSBV *right = 0;
    if (a->head && b->head) {
        for (tagSBV *left = a->head; left; left = left->next) {
            right = SbvFindNode(b, right, left->firstBit);
            if (right && (left->bits & right->bits))
                return 1;
        }
    }
    return 0;
}

// @ 0x101a9a80 open regalloc: the build delays saving esi until after the empty check and compares the chunk positions in reverse order
int SbvIsSubset(tagBV *a, tagBV *b)
{
    tagSBV *right = b->head;
    if (!right)
        return a->head == 0;
    tagSBV *left = a->head;
    while (left) {
        unsigned long first = right->firstBit;
        if (first <= left->firstBit) {
            if (first < left->firstBit || (left->bits & right->bits) != right->bits)
                return 0;
            right = right->next;
            if (!right)
                break;
        }
        left = left->next;
    }
    if (right)
        return 0;
    return 1;
}

// Inlined SbvGetNode from operations.cpp.
static __forceinline tagSBV *FindChunk(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV *node = bv->head;
    while (node && node->firstBit < first)
        node = node->next;
    if (node && node->firstBit != first)
        return 0;
    return node;
}

// @ 0x1009e8f0 forced 0,1,5,6,10,11,3,4,8,7,2,9; counts entry=1000 bi@1.0=0:0:0 fill; speed off
void SbvClrBit(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV *node = bv->head;
    while (node && node->firstBit < first)
        node = node->next;
    if (node) {
        if (node->firstBit != first)
            return;
    } else {
        node = 0;
    }
    if (node) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (!node->bits)
            SbvFreeNode(bv, node);
    }
}

// @ 0x100d3900 open regalloc: the original keeps bit in edi and uses edx for both a missing node and the boolean result
unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = FindChunk(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}
