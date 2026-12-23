// build: ltcg
#include "replace_src.h"

// Tuple::ReplaceAndUnlinkSrc (replace_and_unlink_src.cpp), which the original has inlined below; its own callees are
// calls here.
static __forceinline Tuple *replaceAndUnlinkSrc(Tuple *t, Tuple *old, Tuple *leaf)
{
    int gcPtr = 0;
    if (old->kind == 6 && leaf->kind == 6 && (old->flags & 0x80))
        gcPtr = 1;
    if (leafKindMask(leaf->kind))
        leaf = Tuple::UseLeaf(leaf);
    leaf->next = old->next;
    old->next = leaf;
    if (leafKindMask(old->kind) && (old->operandFlags & 0x80))
        Tuple::ReplaceMemRefReg(t, old, leaf);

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
        Tuple::UnlinkMemRefRegs(t, old);
    if (leafKindMask(leaf->kind) && memRefKindMask(leaf->kind) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    if (gcPtr)
        leaf->set_isGcPtrRef(1);
    return leaf;
}

// @ 0x100db620 forced 0,4,5,6,7,9,10,12,14,15,16,17,19,20,23,25,18,1,2,3,21,22,11,13,8/24; cse L2#26 off; cse L2#32 off; cse L2#25 off; cse L2#31 off; recalc k1 on
Tuple *Tuple::ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf)
{
    Tuple *result = replaceAndUnlinkSrc(t, old, leaf);
    Free(old);
    return result;
}
