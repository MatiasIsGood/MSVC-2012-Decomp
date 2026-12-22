// Machine-dependent questions about the register class a value belongs to.
#include "tuple.h"

// @ 0x101ab430 forced 0,1,2,4,3
int NColMdCanEnregType(TupleType type)
{
    unsigned short kind = (unsigned short)type.bits & 0xfff;
    if (kind > 4 || kind == 3)
        return 0;
    return (type.bits & 0x1f000) != 0x5000;
}

// @ 0x1009cbb0 forced 0,1,7,2,3,4,6,5
int NColMdGetRegClassIndexFromType(TupleType type)
{
    int base = type.BaseType();
    if (base <= 3)
        return 0;
    if (base != 5) {
        if (base == 6)
            return 0;
        if (base > 14)
            return 2;
    }
    return 1;
}
