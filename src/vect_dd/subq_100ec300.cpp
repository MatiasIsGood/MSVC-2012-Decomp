// Trapezoidal Banerjee dependence test.
#include "tuple.h"

struct tagDDReference;
struct Subscript;

class DataDependence {
private:
    static bool __fastcall DD_Trapezoidal_Banerjee(unsigned int dir, tagDDReference *ref1,
                                                   Subscript *sub1, tagDDReference *ref2,
                                                   Subscript *sub2, int n, Tuple **const out);
};

// @ 0x100ec300 open 0% partial: only the signature (private static __fastcall member) is pinned; the Banerjee bound computation is not reproduced
bool __fastcall DataDependence::DD_Trapezoidal_Banerjee(unsigned int dir, tagDDReference *ref1,
                                                        Subscript *sub1, tagDDReference *ref2,
                                                        Subscript *sub2, int n, Tuple **const out)
{
    (void)dir;
    (void)ref1;
    (void)sub1;
    (void)ref2;
    (void)sub2;
    (void)n;
    (void)out;
    return false;
}
