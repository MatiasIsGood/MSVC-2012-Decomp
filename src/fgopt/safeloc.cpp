#include "tuple.h"

// @ 0x10049620 forced 0,4,5,7,8,6,1,2,3
int __fastcall FgSafeLocation(Tuple *t)
{
    if ((t->flags & 8) && t->opcode != 0x54e && t->opcode != 0x54c && t->opcode != 0x548)
        return 0;
    if (t->opcode == 0x551 || Tuple::HasFallThrough(t))
        return 0;
    return 1;
}
