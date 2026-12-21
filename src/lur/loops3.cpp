#include "lur.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x101d2030 forced 0,1,2,4,3,5,6,7,8,9,10
int __fastcall LurContainedInLoop(tagLOOP *loop, Tuple *t)
{
    if (t->kind == KIND_SSA_DEF)
        return 0;
    _ReadWriteBarrier(); // The block walk reads kind again, including on the first iteration.
    while (t->kind != KIND_BLOCK)
        t = t->prev;
    BlockNest *b = (BlockNest *)t->field_28;
    if (b && b->owner == loop)
        return 1;
    tagLOOP *owner = b->owner;
    if (!owner)
        return 0;
    return LurContainedInNests(loop, owner) != 0;
}

// @ 0x101d2d10 forced 0,1,8,9,2,4,5,6,3,7
int __fastcall LurInvariantDef(tagLOOP *loop, Tuple *t)
{
    if (t->opcode == 0x529) {
        tagBLOCK *b = Tuple::FindBlock(t);
        if (b == loop->header)
            return 1;
        tagLOOP *owner = ((BlockNest *)b)->owner;
        if (owner == loop)
            return 0;
        if (LgIsParentLoop(owner, loop))
            return 0;
    } else if (LurContainedInLoop(loop, t))
        return 0;
    return 1;
}
