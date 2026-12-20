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

// @ 0x100b5710 open schedule: the profile keeps a separate pop esi/ret for the no-op path; ordinary builds tail-merge the two epilogues (71 vs 73 bytes).
void __fastcall LoFinalOptimizeRet(Tuple *t)
{
    if (!tls_dd08)
        return;
    if (t->src->reg)
        return;
    if (LoFinalIsBranchTarget(t))
        return;
    if (LoFinalIsBranchFallThru(t))
        return;
    t->opcode = MapOpcode(0x213);
}
