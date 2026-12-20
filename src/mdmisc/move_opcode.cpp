#include "tuple.h"

// @ 0x1013e8a0 open 100% regalloc: layout 0,1,11/2,3,4,5,6,7,8,9,10 still zero-extends both masked sizes.
unsigned long MdmFixMovOpcode(Tuple *t, Tuple *src, Tuple *dst)
{
    if (t->opcode != 0x13b)
        return 0x4f6;
    if ((src->type.BaseType() == 5) != (dst->type.BaseType() == 5)) {
        unsigned short from = src->type.bits & 0xfff;
        unsigned short to = dst->type.bits & 0xfff;
        if (to >= from && (to == 4 || to == 8) && (from == 4 || from == 8))
            return 0x13e;
    }
    return 0x4f6;
}
