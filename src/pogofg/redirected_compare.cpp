// build: ltcg
// A compare whose outcome is known on one way into its block is jumped over on that way: the counts follow.
#include "flow_counts.h"

CHECKED_READ(kind)

__declspec(thread) ThreadBlock tls_0;
enum POGOBRANCHSTATUS { BRANCH_NORMAL, BRANCH_REVERSED, BRANCH_NEVER_TAKEN, BRANCH_ALWAYS_TAKEN, BRANCH_DEAD };
struct tagPOGOBRANCHINFO {
    tagPOGOBRANCHINFO *next;
    unsigned short id;                                  // 0x4
    unsigned short field_6;
    int type;                                           // 0x8
    POGOBRANCHSTATUS status;                            // 0xc
    unsigned char copy;                                 // 0x10
};
enum POGOBRANCHTYPE { BRANCH_TYPE_0 = 0 };
struct tagPOGOCALLSITE {
    char field_0[0x18];
    tagPOGOBRANCHINFO **branches;                       // 0x18
    char field_1c[0x18];
    unsigned short branchBuckets;                       // 0x34
};

// The next ones are marked in other files; the linker needs to see here that they only read.
__declspec(noinline) tagPOGOBRANCHINFO *PogoLookupBranchInfoFromData(tagPOGOCALLSITE *site, unsigned id, unsigned copy,
                                                                     POGOBRANCHTYPE type)
{
    for (tagPOGOBRANCHINFO *info = site->branches[id % site->branchBuckets]; info; info = info->next)
        if (info->id == id && info->copy == copy && info->type == type)
            return info;
    return 0;
}
__declspec(noinline) tagPOGOBRANCHINFO *PogoLookupBranchInfo(tagPROBEINFO *probe)
{
    return PogoLookupBranchInfoFromData((tagPOGOCALLSITE *)probe->counters, probe->id, probe->copy,
                                        (POGOBRANCHTYPE)probe->merged);
}
__declspec(noinline) POGOBRANCHSTATUS PogoGetBranchStatus(tagPROBEINFO *probe)
{
    if (probe->merged == 5)
        return BRANCH_DEAD;
    if (probe->merged > 2)
        return BRANCH_NORMAL;
    tagPOGOBRANCHINFO *info = PogoLookupBranchInfo(probe);
    if (!info)
        return (POGOBRANCHSTATUS)6;
    return info->status;
}
__declspec(noinline) int PogoBranchStatusIsLive(POGOBRANCHSTATUS status)
{
    return status == BRANCH_NORMAL || status == BRANCH_REVERSED;
}
void PogoFgPushCountsUp(Tuple *, __int64);

__declspec(noinline) Tuple *Tuple::FindNextInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}
__declspec(noinline) Tuple *GoptFindNextCompareInstr(tagBLOCK **block, Tuple **compare, __int64 count)
{
    *compare = 0;
    unsigned jumps = 0;
    Tuple *t = (*block)->first;
    for (;;) {
        t = Tuple::FindNextInstrBB(t);
        if (!t) {
            if (count && (*block)->count >= count)
                (*block)->count -= count;
            *block = (*block)->next;
            if (!*block)
                break;
            t = (*block)->first;
            continue;
        }
        if (Read_kind(t) == KIND_BRANCH && !MayFallThrough(t) && Tuple::HasBranchLabel(t) && !(t->flags & TUPLE_FLAG_8)) {
            if (count && (*block)->count >= count)
                (*block)->count -= count;
            t = t->label->symbol->label;
            *block = t->block;
            if (++jumps > 10)
                break;
            continue;
        }
        if (t->opcode == 0x512) {
            if (*compare)
                break;
            *compare = t;
            continue;
        }
        if (t->operation != 1 && t->operation != 2 && t->operation != 0x12)
            break;
    }
    return t;
}

static __forceinline bool Splits(Tuple *t) { return Read_kind(t) == KIND_BRANCH && (Read_condition(t) || IsConditionalOpcode(t)); }

// `from` is what led to the compare: a branch, a switch, or a case of one.
// With `prio _allDead$1 last; prio _target$1 last; spill _counted$1; reg _anyJump$1 edx; reg _onlyBranches$1#2 edx` only
// the block that clears allDead stands elsewhere: the original has it behind the jump out of the next loop. c2force's
// `layout *,62,75,76,...,116` puts it there and the function is byte-exact; written out for a marker, the order of all
// 117 blocks is longer than the 255 characters c2force takes.
// @ 0x1020b530 open 97% layout: byte-exact with five register lines and one block moved, an order too long for a marker
void PogoFgFixRedirectedCompare(Tuple *from, Tuple *branch, int taken, int fallsThrough)
{
    tagPROBEINFO *probe = branch->probe;
    int counted = 0;
    Tuple *target;
    unsigned char fromKind = from->kind;
    if (fromKind != KIND_BRANCH) {
        if (fromKind == KIND_SWITCH)
            target = from->condition;
        else
            target = from->prev;
    } else {
        if (fallsThrough)
            target = from->next;
        else
            target = from->label->symbol->label;
    }
    tagBLOCK *block;
    if (target->kind == KIND_LABEL)
        block = target->block;
    else
        block = (tagBLOCK *)target->probe;
    int side = 1;
    __int64 count;
    if (IsJump(from)) {
        if (!fallsThrough) {
            int allDead = 1;
            int onlyBranches = 1;
            int anyJump = 0;
            for (tagARC *arc = block->preds; arc; arc = arc->nextPred) {
                Tuple *last = arc->from->last->prev;
                if (Read_kind(last) != KIND_BRANCH) {
                    allDead = 0;
                    break;
                }
                if (IsJump(last)) {
                    last = last->prev;
                    if (!Splits(last))
                        continue;
                }
                if (Read_kind(last) != KIND_BRANCH || (last->flags & TUPLE_FLAG_8)) {
                    allDead = 0;
                    break;
                }
                if (Splits(last) && PogoGetBranchStatus(last->probe) != BRANCH_DEAD) {
                    allDead = 0;
                    break;
                }
                if (IsJump(last))
                    anyJump = 1;
                else
                    onlyBranches = 0;
            }
            if (anyJump && !onlyBranches && allDead)
                return;
        }
        __int64 moved = 0;
        for (;;) {
            if (from->kind == KIND_BLOCK && !State()->keepRegions) {
                if (!counted)
                    count = from->block->count + moved;
                break;
            }
            from = from->prev;
            if (!(from->flags & TUPLE_IS_INSTR))
                continue;
            tagPROBEINFO *passed = from->probe;
            if (!passed)
                continue;
            if (passed->kind == PROBE_BRANCH) {
                count = passed->notTaken + moved;
                counted = 1;
                if (State()->keepRegions)
                    break;
            } else if (passed->kind == PROBE_INTRINSIC) {
                moved -= passed->notTaken;
            }
        }
    } else if (Splits(from)) {
        count = from->probe->taken;
    } else {
        Tuple *label;
        if (fromKind == KIND_SWITCH) {
            label = from->condition;
            count = from->probe->defaultCount;
            from = (Tuple *)from->cases;
        } else {
            label = ((SwitchCase *)from)->label;
            count = 0;
        }
        for (; from; from = from->next) {
            SwitchCase *item = (SwitchCase *)from;
            if (item->label == label)
                count += item->counts->count;
        }
    }
    if (!count)
        return;
    if (!PogoBranchStatusIsLive(PogoGetBranchStatus(probe))) {
        if (!probe->taken)
            side = 0;
    } else {
        side = taken;
    }
    Tuple *compare;
    GoptFindNextCompareInstr(&block, &compare, count);
    __int64 available = side ? probe->taken : probe->notTaken;
    if (count > available) {
        PogoFgPushCountsUp(from, available - count);
        count = available;
    }
    if (side)
        probe->taken -= count;
    else
        probe->notTaken -= count;
    if (!State()->keepRegions && block->count >= count)
        block->count -= count;
}
