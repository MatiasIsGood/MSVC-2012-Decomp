// Lowering: the explicit push/pop register instructions.
#include "fleet/lower_main.h"

// @ 0x100b1760 exact
Tuple * __fastcall LoMakePushReg(int reg, Tuple *where)
{
    return Tuple::MakeBinary(0x1fd, g_103fa7b8,
                             Tuple::MakePhysReg(5, g_103fa7b8),
                             Tuple::MakePhysReg(reg, g_103fa7b8),
                             Tuple::MakePhysReg(5, g_103fa7b8),
                             Tuple::InsertAfter, where);
}

// @ 0x100b16f0 forced frame align pad
Tuple * __fastcall LoMakePopReg(int reg, Tuple *where)
{
    Tuple *pop = Tuple::MakeUnary(0x1d4, g_103fa7b8,
                                  Tuple::MakePhysReg((unsigned long)reg, g_103fa7b8),
                                  Tuple::MakePhysReg(5, g_103fa7b8),
                                  Tuple::InsertAfter, where);
    Tuple::AppendDst(pop, Tuple::MakePhysReg(5, g_103fa7b8));
    return pop;
}
