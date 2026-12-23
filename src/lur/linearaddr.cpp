// Decide whether a tuple is an opcode that produces a linear address.
#include "tuple.h"

// @ 0x10089730 forced 0,7,8,1,2,3,6,4,5
int __fastcall LurOpcodeForLinearAddress(Tuple *t)
{
    int op = t->opcode;
    if (op == 0x52c)
        return 1;
    if (op == 0x52e || op == 0x530)
        return 1;
    if (op == 0x514) {
        if (8 == (unsigned short)(t->dst->type.bits & 0xfff)) {
            if ((unsigned short)(t->src->type.bits & 0xfff) < 8)
                return 1;
        }
    }
    return 0;
}
