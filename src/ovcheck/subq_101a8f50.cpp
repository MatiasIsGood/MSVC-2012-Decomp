// Did a constant-folded 64-bit multiply overflow the size of its type?
#include "tuple.h"

// OvTypeMask: the all-ones mask of each byte size, as 64-bit words (also holds the sign bit words).
extern const unsigned __int64 g_10001920[];

// @ 0x101a8f50 open 92% regalloc: the 64-bit operands have swapped homes (esi/ebx/edi) and the profile block order (unsigned path after the signed one) differs; the original also seems to return 1 for a zero second operand
int __fastcall OvMultiplyOverflowed(__int64 a, __int64 b, TupleType type)
{
    unsigned sz = type.bits & 0xfff;

    if (a == 0 || b == 0)
        return 0;
    if ((type.bits & 0x1f000) == 0x2000) {
        if (((((unsigned __int64)a * (unsigned __int64)b) & g_10001920[sz]) / (unsigned __int64)a) !=
            (unsigned __int64)b)
            return 1;
        return 0;
    } else {
        int sh = (8 - sz) * 8;
        if ((((a * b) << sh >> sh) / a) != b)
            return 1;
        return 0;
    }
}
