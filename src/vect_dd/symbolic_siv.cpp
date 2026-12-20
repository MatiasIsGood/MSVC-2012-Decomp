#include "vect.h"
struct DVLIST;
class DataDependence {
    static bool DD_Test_Symbolic_SIV(int, Tuple **const, Subscript *, Subscript *,
        int, Tuple *, int, Tuple *, int, Tuple *, int, Tuple *, int, DVLIST *, Tuple **);
};

// Both paths in this build report possible dependence. The matching-symbol
// path bypasses the loads of the two integer coefficients. Volatile reads
// retain those loads even though the result is independent of their values.
// @ 0x101b2250 forced 0,6,7/1,2,3,4,5; reg t145 edx; reg t146 ecx; speed off
bool DataDependence::DD_Test_Symbolic_SIV(int, Tuple **const, Subscript *, Subscript *,
    volatile int a, Tuple *x, int offsetA, Tuple *extraA, volatile int b, Tuple *y, int, Tuple *extraB,
    int, DVLIST *, Tuple **)
{
    if (x && y && x->sym == y->sym && !offsetA && !extraA && !extraB)
        return true;
    (void)a;
    (void)b;
    return true;
}
