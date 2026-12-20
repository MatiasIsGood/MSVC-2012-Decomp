#include "lur.h"

// @ 0x10089aa0 forced 0,1,3,2,4,5,6,7,8
int __fastcall LurStillInLoop(tagLOOP *loop, Tuple *t)
{
    // The entry test and the backward scan read kind separately.
    if (((volatile Tuple *)t)->kind == KIND_SSA_DEF)
        return 0;
    while (t->kind != KIND_SSA_REF)
        t = t->prev;
    BlockNest *nest = (BlockNest *)t->field_28;
    if (!nest || nest->owner != loop)
        return 0;
    return 1;
}
