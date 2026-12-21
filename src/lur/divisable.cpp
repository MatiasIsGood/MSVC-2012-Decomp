// Fixed trip count tests of the loop unroller (lur.obj).
#include "lur.h"

union LurTripVal {
    __int64 full;
    struct { int lo; int hi; };
};

struct LurTrip {
    char pad_0[0x30];
    LurTripVal trip;
};

// @ 0x10172e60 forced copyprop L4#1 off; copyprop L4#5 off
int __fastcall LurDivisableFixedTrip(tagLOOP *loop, int n)
{
    int divisible = 0;
    LurTripVal v = ((LurTrip *)loop->lur)->trip;
    if (v.lo != divisible || v.hi != divisible) {
        if (v.full % n == 0)
            divisible = 1;
    }
    return divisible;
}
