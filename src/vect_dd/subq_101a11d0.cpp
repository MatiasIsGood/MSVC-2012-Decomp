// Is this tuple a simple induction-variable expression?
#include "tuple.h"

class DataDependence {
private:
    static bool __fastcall DD_SimpleIVExpression(Tuple *t);
};

// @ 0x101a11d0 open 1%
bool __fastcall DataDependence::DD_SimpleIVExpression(Tuple *t)
{
    (void)t;
    return false;
}
