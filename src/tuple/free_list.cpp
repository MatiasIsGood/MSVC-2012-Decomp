#include "tuple.h"

static __forceinline unsigned kindMask(Tuple *t, unsigned mask)
{
    unsigned bits = (1u << t->kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

static __forceinline bool hasPrev(Tuple *t)
{
    return kindMask(t, 0xaffff000) && t->kind != 0x1d;
}

// @ 0x1007cdc0 forced 0,1,2,3,4,5,6,7,8,12,13,14,15,9,10,11; cse L14 off; frame align pad
void Tuple::FreeList(Tuple *list)
{
    Tuple *prev = 0;
    int linked = 0;
    if (list && hasPrev(list)) {
        prev = list->prev;
        linked = 1;
    }
    Tuple *t;
    while ((t = list) != 0) {
        if (linked && hasPrev(t))
            t->prev = prev;
        list = t->next;
        if (kindMask(t, 0xffe)) {
            if (kindMask(t, 0x60) && !(t->operandFlags & 0x8000)) {
                t->src = 0;
                t->dst = 0;
            }
        }
        Free(t);
    }
}
