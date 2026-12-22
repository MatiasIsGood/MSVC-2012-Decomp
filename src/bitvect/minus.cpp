// build: /O2 /Oy-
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

// @ 0x10057e60 forced 0,1,2,3,4,5,18,19,20,6,17,7,8,9,10,12,13,14,16,11,15; speed on; prio dst first; reg dst ebx; prio t268 last
void SbvMinus(tagBV *dst, tagBV *src)
{
    tagSBV *a = dst->head;
    tagSBV *b = src->head;
    while (a && b) {
        unsigned long right = b->firstBit;
        unsigned long left = a->firstBit;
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

// An exhausted source releases the entire remaining destination suffix.
static __forceinline void releaseSuffix(tagBV *bv, tagSBV *first)
{
    tagSBV *prev = bv->head;
    int pool = bv->pool;
    while (prev && prev->next != first)
        prev = prev->next;
    if (prev)
        prev->next = 0;
    else
        bv->head = 0;
    tagSBV *last = first;
    while (last->next)
        last = last->next;
    if (tls_450.first[pool])
        tls_450.last[pool]->next = first;
    else
        tls_450.first[pool] = first;
    tls_450.last[pool] = last;
}

static __forceinline void ReturnList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (tls_450.first[pool])
            tls_450.last[pool]->next = bv->head;
        else
            tls_450.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls_450.last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

// @ 0x100d68b0 open 88% regalloc: block order and TLS addressing differ across the node and suffix release paths
void SbvAnd(tagBV *dst, tagBV *src)
{
    tagSBV *b = src->head;
    tagSBV *a = dst->head;
    if (!b) {
        ReturnList(dst);
        return;
    }
    while (a) {
        if (!b) {
            releaseSuffix(dst, a);
            return;
        }
        unsigned long right = b->firstBit;
        unsigned long left = a->firstBit;
        tagSBV *next;
        if (left == right) {
            a->bits &= b->bits;
            next = a->next;
            if (!a->bits)
                releaseNode(dst, a);
            b = b->next;
        } else if (left < right) {
            next = a->next;
            releaseNode(dst, a);
        } else {
            next = a;
            b = b->next;
        }
        a = next;
    }
}
