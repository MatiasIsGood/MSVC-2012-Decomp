#include "builder_types.h"

// @ 0x100ae740 forced 0,1,2,4,3; reg base eax; reg t176 ecx; speed off
__int64 Tuple::FixIval(__int64 value, TupleType type)
{
    unsigned shift = (8 - (type.bits & 0xfff)) * 8;
    unsigned base = (type.bits >> 12) & 31;
    if (base == 2 || base == 4)
        value &= ~0ui64 >> shift;
    else
        value = (value << shift) >> shift;
    return value;
}
