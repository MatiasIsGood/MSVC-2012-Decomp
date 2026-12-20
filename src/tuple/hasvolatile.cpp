// tuple.obj: whether a tuple touches volatile storage.
// build: /O2
#include "tuple.h"

// An operand (the kinds 1 to 6) is volatile by a flag of its own; an instruction is when a source of it is
// or a destination of it is.
// @ 0x100641c0 forced 0,1,6,7,3,4,5,2; reg t136 edx
int Tuple::HasVolatile(Tuple *t)
{
    int r = 0;
    if (((1 << t->kind) & 0x7e) != 0) {
        if (t->operandFlags & 0x100)
            r = 1;
    } else if (t->flags & TUPLE_IS_INSTR) {
        if (HasVolatileSrc(t))
            r = 1;
        else if (HasVolatileDst(t))
            r = 1;
    }
    return r;
}
