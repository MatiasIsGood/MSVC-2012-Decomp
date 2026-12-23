// Lowering: choosing the multiply opcode for a tuple.
#include "tuple.h"

extern unsigned long __fastcall MapOpcode(unsigned long op);

static __forceinline unsigned short SizeOfBits(unsigned bits)
{
    unsigned short size = (unsigned short)bits & 0xfff;
    return size;
}

// @ 0x1019b270 open 100% regalloc: with `headmerge L3#1 off; prio _bits$1 first; reg _bits$1 eax; 0,1,3,5,4/2; reg t162 edx` only two bytes differ: the second mask is `and ax, dx` where the original has `and dx, ax`
Tuple *__fastcall LoMul(Tuple *t)
{
    unsigned bits = t->type.bits;
    if (((1u << ((bits >> 12) & 0x1f)) & 0x1e) != 0) {
        if ((unsigned short)(bits & 0xfff) <= 1)
            t->opcode = MapOpcode(0xf4);
        else
            t->opcode = MapOpcode(0xf5);
    } else {
        t->opcode = MapOpcode(0x166 + (SizeOfBits(t->type.bits) == 4));
    }
    return t;
}
