#include "storage.h"

static __forceinline void releaseNode(tagBV *bv, tagSBV *node)
{
    int pool = bv->pool;
    tagSBV *prev = bv->head;
    while (prev && prev->next != node)
        prev = prev->next;
    if (prev)
        prev->next = node->next;
    else
        bv->head = node->next;
    node->next = 0;
    if (tls_450.first[pool])
        tls_450.last[pool]->next = node;
    else
        tls_450.first[pool] = node;
    tls_450.last[pool] = node;
}

// @ 0x10057e60 open 81% frame: dst spills to an extra stack slot when the empty node is returned to its pool.
void SbvMinus(tagBV *dst, tagBV *src)
{
    tagSBV *a = dst->head;
    tagSBV *b = src->head;
    while (a && b) {
        unsigned long left = a->firstBit;
        unsigned long right = b->firstBit;
        if (left < right) {
            a = a->next;
        } else if (left > right) {
            b = b->next;
        } else {
            a->bits &= ~b->bits;
            b = b->next;
            if (!a->bits) {
                tagSBV *node = a;
                a = a->next;
                releaseNode(dst, node);
            } else {
                a = a->next;
            }
        }
    }
}
