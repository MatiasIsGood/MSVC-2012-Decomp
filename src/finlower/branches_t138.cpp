// Branch-target and fall-through tests on the final instruction (finlower.obj).
#include "tuple.h"

extern __declspec(thread) int tls_dd08;
unsigned long __fastcall MapOpcode(unsigned long op);

// @ 0x100b56f0 forced 0,1,4,5,2,3; reg t ecx
int __fastcall LoFinalIsBranchTarget(Tuple *t)
{
    do {
        t = Tuple::FindPrevLabelOrInstr(t);
        if (!t)
            return 0;
        if (t->kind != KIND_LABEL)
            return 0;
    } while (!t->src);
    return 1;
}

int __fastcall LoFinalIsBranchFallThru(Tuple *t);

// @ 0x100b5710 forced 0,1,2,3,5,4
void __fastcall LoFinalOptimizeRet(Tuple *t)
{
    if ((tls_dd08 && !t->src->reg && LoFinalIsBranchTarget(t))
        || LoFinalIsBranchFallThru(t))
        t->opcode = MapOpcode(0x213);
}
