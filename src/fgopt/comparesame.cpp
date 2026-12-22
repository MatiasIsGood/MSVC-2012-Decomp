// build: ltcg
// Whether two compare instructions can be merged.
#include "tuple.h"

extern const __int64 Opcode_dope[];
extern const unsigned char TupCCReverse[];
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

// The tuples that set the condition of a conditional branch; null for any other tuple.
static __forceinline Tuple *CondSetters(Tuple *t)
{
    Tuple *setters = 0;
    if (t->kind == 0x11)
        setters = t->condSetterList;
    return setters;
}

// @ 0x10185d70 forced 0,2,3,4,5,6,7,8,9,10,11,12,13,24,25,1,14,15,16,17,18,19,20,21,23,22; cse L9#3 off; cse L11#3 off; cse L14#3 off; cse L14#4 off; cse L16#3 off; frame align pad; reg t273 eax
int __fastcall FgAreSameCompare(Tuple *a, Tuple *b, Tuple *branch, int invert, int reject)
{
    if (FgMdInstrsMatch(a, b))
        return 1;
    if (!CondSetters(branch))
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
    } else if (reject) {
        return 0;
    }
    return 1;
}
