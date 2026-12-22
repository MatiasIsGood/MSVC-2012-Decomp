// Whether two tuple types are equivalable for the optimiser.
#include "tuple.h"

#define BASE(t) (((t).bits >> 12) & 0x1f)
#define SIZE(t) ((t).bits & 0xfff)
#define IS_NUMBER(t) ((1 << BASE(t)) & 0x1e)
#define IS_POINTER(t) (BASE(t) == 6 || BASE(t) == 7)

// @ 0x10196ba0 forced 0,1,13,2,3,6,7,12,8,9,10,4,5,11; order 3 3 < 2
unsigned char __fastcall GoptEquivable(TupleType a, TupleType b)
{
    if (a.bits == b.bits)
        return 1;
    if (IS_NUMBER(a))
        return (IS_NUMBER(b) || IS_POINTER(b)) && SIZE(a) >= SIZE(b);
    if (IS_POINTER(a))
        return SIZE(a) >= SIZE(b);
    return 0;
}
