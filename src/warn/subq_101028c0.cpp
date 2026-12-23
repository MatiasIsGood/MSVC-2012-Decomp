// @ 0x101028c0 open 91% regalloc: loop/block/t/at land in edx/ebx/edi/esi instead of edi/edx/esi/ecx (c2force refuses those moves, prio first does not help); frame 0x10 vs 0x14; size read as dword mask instead of movzx word; block order is profile-driven
// build: ltcg
#include "tuple.h"

struct tagSYMBOL;
struct tagBV;
struct tagBLOCK;
struct tagNATURALLOOP;
struct LoopBlock {
    tagBLOCK *block;
    LoopBlock *next;
};
struct tagNATURALLOOP {
    char field_0[8];
    tagNATURALLOOP *next;
    LoopBlock *blocks;
};
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[0xc];
    Tuple *marker, *last;
    char field_24[0x8c];
    tagNATURALLOOP *loop;
    int field_b4;
    int number;
};
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char kind;
    char field_9[3];
    tagSYM *root, *next;
    int field_14;
    Tuple *definition;
    char field_1c[8];
    int size, offset;
    char field_2c[0xc];
    unsigned long index;
    char field_3c[0x28];
};
int WrnKnowableValueAnalysis(Tuple *value, Tuple *at, __int64 &result, unsigned depth);
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int isSigned, unsigned size, unsigned char cond);
// The real body; noinline keeps the call, and the whole-program link learns
// from it that the call keeps edx (the block pointer).
__declspec(noinline) Tuple *Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}
static __forceinline int IsBranchOpcode(unsigned op)
{
    if (op == 0x54d)
        return 1;
    if (op <= 0x5bb)
        return 0;
    return op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}
// Whether a loop may not iterate: the branch in front of the loop header is
// compared when both of its values are knowable.
int __fastcall WrnGetLoopMayNotIter(tagNATURALLOOP *loop)
{
    tagBLOCK *block = loop->blocks->block;
    Tuple *t = Tuple::FindPrevInstrBB(block->last);
    if (!t || t->kind != 0x11)
        return 0;
    if (!t->field_3c && !IsBranchOpcode(t->opcode))
        return 0;
    tagSYM *sym = t->src->next->sym;
    Tuple *def = sym->definition;
    tagBLOCK *at = 0;
    for (tagARC *arc = block->incoming; arc; arc = arc->nextIn) {
        if (arc->source->loop == loop)
            break;
        if (at)
            return 0;
        at = arc->source;
    }
    if (!at)
        return 0;
    __int64 a, b;
    if (!WrnKnowableValueAnalysis(def->src, at->last, a, 0xa))
        return 0;
    if (WrnKnowableValueAnalysis(def->src->next, at->last, b, 0xa))
        return GoptIntCmpEval(a, b, (def->type.bits & 0x1f000) == 0x1000, def->type.bits & 0xfff,
                             t->condition & 0x1f);
    return 1;
}
