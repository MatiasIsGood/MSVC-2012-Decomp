// build: ltcg
#include "replace_src.h"

// The original has these two inlined here (replacememrefreg.cpp and operand_lists.cpp have them on their own).
static __forceinline void replaceMemRefReg(Tuple *t, Tuple *from, Tuple *to)
{
    Tuple *parent;
    Tuple *ref = Tuple::FindMemRef(t, from, &parent);
    if (ref->src == from)
        ref->src = to;
    else
        ref->dst = to;
    from->operandFlags &= ~0x80;
    to->operandFlags |= 0x80;
}
static __forceinline void unlinkMemRefRegs(Tuple *t, Tuple *mem)
{
    Tuple *base = mem->src;
    if (base && !(mem->operandFlags & 0x8000)) {
        base->operandFlags &= ~0x80;
        Tuple::UnlinkSrc(t, base);
        base->operandFlags |= 0xc0;
    }
    Tuple *index = mem->dst;
    if (index && !(mem->operandFlags & 0x8000)) {
        index->operandFlags &= ~0x80;
        Tuple::UnlinkSrc(t, index);
        index->operandFlags |= 0xc0;
    }
}
// Puts `leaf` in the place of the source `old` and gives `leaf` back; `old` is unlinked, not freed.
// @ 0x100da550 forced 0,1,2,3,19,20,4,5,7,21,9,10,11,12,13,25,14,16,6,8,22,33,34,39,23,24,35,36,17,18,28,29,37,26,27,40,30,31,32,38/15; cse L22#5 off; cse L24#6 off; cse L22#4 off; cse L24#5 off; counts entry=1000 fill; speed on; reg _leaf$1 ebx; reg t419 edi
Tuple *Tuple::ReplaceAndUnlinkSrc(Tuple *t, Tuple *old, Tuple *leaf)
{
    int gcPtr = 0;
    if (old->kind == 6 && leaf->kind == 6 && (old->flags & 0x80))
        gcPtr = 1;
    if (leafKindMask(leaf->kind))
        leaf = UseLeaf(leaf);
    leaf->next = old->next;
    old->next = leaf;
    if (leafKindMask(old->kind) && (old->operandFlags & 0x80))
        replaceMemRefReg(t, old, leaf);

    Tuple *prev = 0;
    for (Tuple *p = t->src; p && p != old; p = p->next)
        prev = p;
    if (prev)
        prev->next = old->next;
    else
        t->src = old->next;
    old->next = 0;
    if (leafKindMask(old->kind))
        old->operandFlags &= ~0x40;
    if (memRefKindMask(old->kind))
        unlinkMemRefRegs(t, old);
    if (leafKindMask(leaf->kind) && memRefKindMask(leaf->kind) && !(leaf->operandFlags & 0x8000))
        AppendSrcMemRefRegs(t, leaf);
    if (gcPtr)
        leaf->set_isGcPtrRef(1);
    return leaf;
}

