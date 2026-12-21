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

// @ 0x100b5570 open 95% layout: skips PAS leaves inline instead of branching to the two advances after the return
unsigned char Tuple::LeafListsAreEquivalent(Tuple *a, Tuple *b)
{
    while (a) {
        while (a && a->kind == KIND_PAS)
            a = a->next;
        while (b && b->kind == KIND_PAS)
            b = b->next;
        if (!a)
            break;
        if (!b || !AreSameFinalLeaf(a, b))
            return 0;
        a = a->next;
        b = b->next;
    }
    while (b && b->kind == KIND_PAS)
        b = b->next;
    if (b)
        return 0;
    return 1;
}

static __forceinline bool IsAuxiliary(Tuple *t)
{
    return (((1u << t->kind) & 0xffe) && (t->operandFlags & 0x80)) ||
           t->kind == KIND_PAS || t->kind == 10;
}

// @ 0x10178980 open 84% frame: omits the original ebp frame and spare stack word before saving esi and edi
Tuple *Tuple::GetListTailBeforeAuxiliaries(Tuple *list)
{
    if (!list || IsAuxiliary(list))
        return 0;
    while (list) {
        Tuple *next = list->next;
        if (!next || IsAuxiliary(next))
            return list;
        list = next;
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

// @ 0x100b8590 open 95% schedule: one kind shift serves both masks (shl edx, cl; mov eax, edx) where the original shifts twice (mov eax, edx; shl eax, cl, then shl edx, cl after the flags store); the blocks are in another order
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
