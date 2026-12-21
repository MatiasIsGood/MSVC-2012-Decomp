// Final-lowering peepholes (finlower.obj).
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

void __fastcall LoFinalXorRegReg(Tuple *t, int setCC);

// @ 0x101a7ce0 forced 0,2,3,1,5,4; reg src edx; reg t138 eax; reg t139 ecx
int __fastcall LfTryAnd0ToXorPeep(Tuple *t)
{
    Tuple *src = t->src;
    if (src->kind != KIND_REG)
        return 0;
    unsigned char kind = src->next->kind;
    _ReadWriteBarrier(); // Reload the constant operand after testing its kind.
    if (kind != 7)
        return 0;
    Tuple *next = src->next;
    if (*(const __int64 *)&next->field_28)
        return 0;
    LoFinalXorRegReg(t, 0);
    return 1;
}
