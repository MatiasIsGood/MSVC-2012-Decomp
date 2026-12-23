// Walks the tuple chains kept for intrinsic branches and adds up their 64-bit counts.
#include "probe_info.h"

#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x47];
    unsigned short flags;                               // 0x47
};
#pragma pack(pop)
struct tagPROBELABELINFO {
    __int64 count;
};
static __forceinline tagPROBELABELINFO *LabelCountOf(Tuple *t) { return *(tagPROBELABELINFO **)&t->line; }

// The masks are returned by value, which keeps the full-width `and` of the original (docs/codegen.md).
static __forceinline int EndsWalk(Tuple *t)
{
    int mask = 1 << t->kind & (1 << KIND_VALUEOP | 1 << KIND_BRANCH);
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int LabelFlag(Tuple *t)
{
    int flag = ((LabelInfo *)t->field_2c)->flags >> 2 & 1;
    if (!flag)
        return 0;
    return flag;
}

// What a conditional branch depends on. Read apart from the rest, which keeps the zeroes it is compared with out of sum's.
static __forceinline int ConditionOf(Tuple *t)
{
    int condition = t->field_3c;
    __assume(condition >= 0);
    return condition;
}
static __forceinline int DependsOnCondition(Tuple *t)
{
    unsigned op;
    return ConditionOf(t) || (op = t->opcode) == OP_BRANCH || (op > 0x5bb && !IsUnconditionalOp(op));
}

// @ 0x102049b0 exact
__int64 __fastcall PogoIntrinBranchFromCount(Tuple *call, Tuple *stop, __int64 count)
{
    __int64 sum = 0;
    for (Tuple *use = call->src; use; use = use->next) {
        Tuple *t = (Tuple *)use->type.bits;
        if (t->kind == KIND_BRANCH && !DependsOnCondition(t)) {
            for (t = t->prev; t; t = t->prev) {
                if (t == stop) {
                    sum += count;
                    break;
                }
                if (t->kind == KIND_LABEL) {
                    if (LabelFlag(t))
                        break;
                    sum += PogoIntrinBranchFromCount(t, stop, count);
                } else if (EndsWalk(t))
                    break;
            }
            if (t == stop || t->kind == KIND_LABEL || t->kind == KIND_BRANCH && !DependsOnCondition(t))
                continue;
        }
        if (t->kind == KIND_BRANCH && DependsOnCondition(t))
            sum += ProbeOf(t)->branch.taken;
        else
            sum += LabelCountOf(t)->count;
    }
    return sum;
}
