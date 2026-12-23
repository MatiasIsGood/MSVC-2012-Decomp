// build: ltcg /Ob1
#include "real_tuple.h"

// Only the fraction bits participate in the test.
// @ 0x101ab3e0 forced 0,1,2,3,5,6,4
unsigned char FPMIsPowTwo(Tuple *tuple)
{
    union {
        float single;
        double wide;
        unsigned __int64 bits;
    } value;
    if (tuple->Size() != 4) {
        value.wide = tuple->real.value;
        if (value.bits & 0xfffffffffffffULL)
            return 0;
    } else {
        _FMrt_r4(&tuple->real, &value.single);
        if (value.bits & 0x7fffffULL)
            return 0;
    }
    return 1;
}
