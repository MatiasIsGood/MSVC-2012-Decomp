// Type matching of actual and formal arguments.
#include "fleet/tuple_s012.h"

// @ 0x10094e80 open 98% schedule: with layout 0,2,5,6,8,7,3,4,1 the same instructions; the original computes and tests base1 first, then base2, and the build interleaves them the other way
int __fastcall InlArgumentsTypeMatch(Tuple *actual, Tuple *formal)
{
    unsigned base1 = actual->type.BaseType();
    unsigned base2 = formal->type.BaseType();
    if ((base1 == 5) != (base2 == 5))
        return 0;
    if (base1 == 5 && base2 == 5)
        return 1;
    if (((1 << base1) & 0x1e) && ((1 << base2) & 0x1e))
        return 1;
    if (((unsigned short)formal->type.bits & 0xfff) >= ((unsigned short)actual->type.bits & 0xfff))
        return 1;
    return 0;
}
