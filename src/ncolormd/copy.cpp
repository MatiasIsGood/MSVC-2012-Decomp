// Whether an instruction tuple is a copy (a move of a value into another place).
#include "tuple.h"

// @ 0x10069170 forced 0,1,3,5,2,6,7,8,9,10,4,15,16,11,12,13,14; tailmerge L15,L22#1 off
int __fastcall NColMdIsCopyInstr(Tuple *t)
{
    unsigned op = t->opcode;
    if (op <= 0x327) {
        if (op >= 0x326)
            return 1;
        if (op < 0x13b)
            return 0;
        if (op <= 0x13d)
            return 1;
        if (op <= 0x141)
            return 0;
        if (op <= 0x143)
            return 1;
        if (op != 0x154 && op != 0x159)
            return 0;
    } else {
        if (op < 0x32a)
            return 0;
        if (op <= 0x32b)
            return 1;
        if (op != 0x33e && op != 0x342)
            return 0;
    }
    return ((unsigned)t->type.bits & 0x1f000) == 0x5000;
}
