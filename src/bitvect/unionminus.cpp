// Evaluate (in - kill) | gen. The subtraction may unlink whole nodes.
#include "storage.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

void SbvCopy(tagBV *, tagBV *);
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);

// @ 0x100d5110 forced 0,1,5,6,7,19,2,8,9,10,11,13,14,15,17,18,4,20,22,23,21,16,12,3; frame align pad; speed off; counts entry=10000 fill
void SbvUnionMinus(tagBV *dst, tagBV *in, tagBV *kill, tagBV *gen)
{
    SbvCopy(dst, in);
    tagSBV *p = dst->head;
    tagSBV *k = kill->head;
    while (p && k) {
        unsigned long base = p->firstBit;
        _ReadWriteBarrier();
        if (base < k->firstBit) {
            p = p->next;
        } else if (base > k->firstBit) {
            k = k->next;
        } else {
            p->bits &= ~k->bits;
            k = k->next;
            if (p->bits) {
                p = p->next;
            } else {
                tagSBV *old = p;
                p = p->next;
                SbvFreeNode(dst, old);
            }
        }
    }
    if (!dst->head) {
        SbvCopy(dst, gen);
        return;
    }
    tagSBV **link = &dst->head;
    p = *link;
    tagSBV *s = gen->head;
    do {
        if (!s)
            return;
        unsigned long base = s->firstBit;
        if (p->firstBit >= base) {
            if (p->firstBit > base) {
                tagSBV *node = SbvAlloc(dst);
                node->firstBit = base;
                node->next = p;
                *link = node;
                p = node;
            }
            p->bits |= s->bits;
            s = s->next;
        }
        link = &p->next;
        p = *link;
    } while (p);
    for (; s; s = s->next) {
        tagSBV *node = SbvAlloc(dst);
        node->firstBit = s->firstBit;
        node->bits = s->bits;
        *link = node;
        link = &node->next;
    }
}
