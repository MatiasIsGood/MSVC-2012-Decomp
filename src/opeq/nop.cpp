// The value a no-op operator folds to, and the constant it builds.
#include "tuple.h"

struct s_realt { float value; };
extern s_realt Flzero, Flone;

// The tests stand in the order the original's code makes them; the author probably wrote a switch, and the test for 0x530,
// which is never reached with that value, is left over from it.
// @ 0x1004cf50 open 91% other: a switch that sets one __int64 and returns it once gives the three result blocks byte for byte, but not the profile's order of tests; written as that order of tests, the -1 is built in edx first
__int64 __fastcall nop_val(Tuple *t)
{
    unsigned op = t->opcode;
    if (op <= 0x52d) return 0;
    if (op == 0x52e) return 1;
    if (op == 0x531) return -1;
    if (op <= 0x533) return 0;
    if (op == 0x530) return 0;
    if (op == 0x534) return 1;
    return 0;
}

// @ 0x1004cef0 forced 0,1,5,2,3,4
Tuple *__fastcall nop_const(Tuple *t)
{
    TupleType ty;
    ty = t->type;
    unsigned mask = (1 << ty.BaseType()) & 0x1e;
    if (mask)
        return Tuple::MakeIntConst(ty, nop_val(t));
    __int64 v = nop_val(t);
    return Tuple::MakeFloatConst(ty, v == 0 ? &Flzero : &Flone);
}
