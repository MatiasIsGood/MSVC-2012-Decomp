// build: ltcg
// Whether two compare instructions can be merged.
#include "tuple.h"

extern __int64 Opcode_dope[];
extern const char TupCCReverse[];
void __fastcall FgInvertConditional(Tuple *a);
unsigned char __fastcall FgMdInstrsMatch(Tuple *a, Tuple *b);

#pragma pack(push, 1)
struct CompareLabel { char field_0[0x37]; Tuple *target; };
#pragma pack(pop)

// This walk preserves edx, which keeps the branch source live across the second call.
__declspec(noinline) Tuple *__fastcall Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & 1)
            return t;
    return 0;
}

// @ 0x10185d70 open 86% schedule: opcode masks share a load and the compiler folds the repeated test
int __fastcall FgAreSameCompare(Tuple *a, Tuple *b, Tuple *branch, int invert, int reject)
{
    if (FgMdInstrsMatch(a, b))
        return 1;
    if (branch->kind != 0x11 || !branch->field_3c)
        return 0;

    unsigned op = a->opcode;
    if (op && op < 0x4f5 && (Opcode_dope[op] & 0x80000000)) {
        if (Opcode_dope[op] & 0x4000)
            return 0;
        if (Opcode_dope[op] & 0x80000)
            return 0;
        // The original tests this bit twice before checking the last mask.
        if (Opcode_dope[op] & 0x80000)
            return 0;
        if (Opcode_dope[op] & 0x4000000)
            return 0;
    }
    if (op != (unsigned)b->opcode)
        return 0;
    if (((unsigned short)a->type.bits ^ (unsigned short)b->type.bits) & 0xfff)
        return 0;
    if (!Tuple::AreSameFinalLeaf(a->src, b->src->next) ||
        !Tuple::AreSameFinalLeaf(a->src->next, b->src) ||
        !Tuple::AreSameFinalLeaf(a->dst, b->dst))
        return 0;

    if (a->opcode != 0x32)
        return 1;
    if (Tuple::FindPrevLabelOrInstrBB(branch) != a)
        return 0;

    // The register in the branch's second source must be unused on both successors.
    Tuple *next = Tuple::FindNextInstr(branch);
    tagSYM *fallthroughReg = branch->src->next->reg;
    if (Tuple::ListUsesReg(next, fallthroughReg))
        return 0;
    Tuple *src = branch->src;
    CompareLabel *label = (CompareLabel *)src->sym;
    Tuple *after = Tuple::FindNextInstr(label->target);
    tagSYM *targetReg = src->next->reg;
    if (Tuple::ListUsesReg(after, targetReg))
        return 0;
    if (!TupCCReverse[branch->condition & 0x1f])
        return 0;
    if (invert) {
        FgInvertConditional(a);
        Tuple::SwapSrcs(a);
        return 1;
    }
    if (!reject)
        return 1;
    return 0;
}
