// Whether two tuple types are equivalable for the optimiser.
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x10196ba0 open 94% schedule: layout 0,1,13,2,3,6,7,12,8,9,10,4,5,11 restores both base-type checks but swaps the size masks and emits mov al,1 instead of xor eax,eax / inc eax
unsigned char __fastcall GoptEquivable(TupleType a, TupleType b)
{
    if (a.bits == b.bits)
        return 1;
    unsigned ab = (a.bits >> 12) & 0x1f;
    if (((1u << ab) & 0x1e) != 0) {
        unsigned bb = (b.bits >> 12) & 0x1f;
        if (((1u << bb) & 0x1e) != 0 || bb == 6 || bb == 7) {
            if ((a.bits & 0xfff) < (b.bits & 0xfff))
                return 0;
            _ReadWriteBarrier(); // Separate this return from the branchless comparison below.
            return 1;
        }
        return 0;
    }
    if (ab == 6 || ab == 7) {
        return (a.bits & 0xfff) >= (b.bits & 0xfff);
    }
    return 0;
}
