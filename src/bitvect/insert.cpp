#include "storage.h"

// Inlined SbvAlloc: a refill reserves ten nodes and returns the first.
static __forceinline tagSBV *allocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_450.first[pool];
    if (node) {
        tls_450.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_450.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_450.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// @ 0x100d6770 forced 0,1,6,8,9,7,2,3,4,5; frame align pad; reg pool ebx; reg prev edi; reg bv edx; reg node ecx; reg item edx; reg t263 esi; reg t274 eax; speed off
tagSBV *SbvAddNode(tagBV *bv, tagSBV *prev)
{
    tagSBV *node = allocateNode(bv);
    if (prev) {
        node->next = prev->next;
        prev->next = node;
    } else {
        node->next = bv->head;
        bv->head = node;
    }
    return node;
}

// Optimize the standalone lookup for speed. SetBit inlines the
// same search under its own size policy.
#pragma optimize("t", on)
// @ 0x10055a30 open 82% regalloc: the indexed TLS address spills and the fast return shares the epilogue
__forceinline tagSBV *SbvGetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = allocateNode(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}
#pragma optimize("", on)

// @ 0x10055950 forced 0,3,4,1,2,5,14,6,7,13,8,9,10,11,12
void SbvSetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}
