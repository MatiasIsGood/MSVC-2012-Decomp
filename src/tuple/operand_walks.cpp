#include "tuple.h"

// @ 0x101056e0 forced 0,1,3,4,11,5,6,7,8,9,10,2~
tagREGION *Tuple::GetRegion(Tuple *t)
{
    tagREGION *region = 0;
    Tuple *p;
    for (p = t; p; p = FindNextLabelOrInstr(p))
        if (p->region)
            break;
    if (p)
        return p->region;
    for (p = t; p; p = FindPrevLabelOrInstr(p))
        if (p->region)
            break;
    if (p)
        region = p->region;
    return region;
}

// Written in place, the two tests of the last loop get a copy in front of it that the original does not have.
static __forceinline bool IsPas(Tuple *t)
{
    return t && t->kind == KIND_PAS;
}

// @ 0x100b5570 forced 0,11,12,2,4,5,7,8,9,10,15,16,14,18,19,13,3,1~,6,17
unsigned char Tuple::LeafListsAreEquivalent(Tuple *a, Tuple *b)
{
    while (a) {
        while (IsPas(a))
            a = a->next;
        while (IsPas(b))
            b = b->next;
        if (!a)
            break;
        if (!b || !AreSameFinalLeaf(a, b))
            return 0;
        a = a->next;
        b = b->next;
    }
    while (IsPas(b))
        b = b->next;
    if (b)
        return 0;
    return 1;
}

// The mask in a local, returned by value, keeps the full-width `and eax, edi` of the original (docs/codegen.md); the
// expression in place lets the compiler narrow both tests to `test edi, eax`.
static __forceinline int auxiliaryKindMask(Tuple *t)
{
    int mask = (1u << t->kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsAuxiliary(Tuple *t)
{
    return (auxiliaryKindMask(t) && (t->operandFlags & 0x80)) || t->kind == KIND_PAS || t->kind == 10;
}

// @ 0x10178980 forced 0,1,2,3,4,5,12,14,6,7,8,9,10,11,13
Tuple *Tuple::GetListTailBeforeAuxiliaries(Tuple *list)
{
    if (!list || IsAuxiliary(list))
        return 0;
    while (list) {
        Tuple *next = list->next;
        if (!next || IsAuxiliary(next))
            return list;
        list = list->next;
    }
    return 0;
}

// The mask in a local, returned by value, keeps the full-width `and` of the original (as in src/tuple/cmpinstrs.cpp).
static __forceinline int leafKindMask(unsigned kind)
{
    int mask = (1 << kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100b8590 forced 0,1,2,3,4,6,7,8,10,5,9; cse L12#4 off; cse L12#5 off
Tuple *Tuple::UnlinkSrc(Tuple *t, Tuple *src)
{
    Tuple *prev = 0;
    for (Tuple *p = t->src; p && p != src; p = p->next)
        prev = p;
    if (prev)
        prev->next = src->next;
    else
        t->src = src->next;
    src->next = 0;
    if (leafKindMask(src->kind))
        src->operandFlags &= ~0x40;
    if ((1u << src->kind) & 0x60)
        UnlinkMemRefRegs(t, src);
    return src;
}
