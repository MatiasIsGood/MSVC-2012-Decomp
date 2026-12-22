// The value a no-op operator folds to, and the constant it builds.
#include "tuple.h"

struct s_realt { float value; };
extern s_realt Flzero, Flone;

// The tests stand in the order the original's code makes them; the author probably wrote a switch, and the test for 0x530,
// which is never reached with that value, is left over from it.
// @ 0x1004cf50 open 91% other: a switch (0x52e, 0x534: 1; 0x531: -1; default 0) gives the three result blocks byte for byte, and with counts v@1=... and speed off also the shared "mov edx, eax", but not the order of tests. Written as that order with one __int64 set on every path, only the 0 block differs in instructions (edx zeroed first, then copied to eax; the original the other way); the counts, prio, swap, copyprop and tailmerge lines tried did not turn it round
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
