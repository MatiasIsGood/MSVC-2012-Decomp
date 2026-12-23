// FgEarlyTailDup (fgopt.obj): copy a tiny return block into every predecessor (speed only).
// The blocks and arcs are the compiler's flow graph; offsets as in probe_info.h.
#include "tuple.h"

struct tagSYM;
struct tagARC;
struct tagBLOCK;

struct tagARC {
    tagARC *nextSucc;               // 0x00
    tagARC *nextPred;               // 0x04
    tagBLOCK *source;               // 0x08
    tagBLOCK *sink;                 // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    tagARC *preds;                  // 0x08
    tagARC *succs;                  // 0x0c
    char field_10[8];
    unsigned flags;                 // 0x18
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};

struct tagFUNC {
    tagSYM *symbol;                 // 0x00
    int field_4;                    // 0x04
    tagFLOWGRAPH *graph;            // 0x08
};

// A reference to a label, listed from the label tuple's src.
struct BranchRef {
    void *field_0;
    BranchRef *next;                // 0x04
    char pad_8[8];
    Tuple *branch;                  // 0x10
};

// The compiler's thread-local state: Speed at +0xdd08, PogoFlag at +0x1073c.
extern __declspec(thread) char tls_8;

enum {
    KIND_CALL = 0x0e,
    KIND_BRANCH = 0x11,
    KIND_PRAGMA = 0x14,
    KIND_TUPLIST = 0x15,
    OPCBRANCH = 0x54d,           // a branch whatever its condition
    OPASM = 0x555,
    OPSIDEEFFECT = 0x577,
    OPPROBE = 0x58f,
    KMASK_BRANCH_SWITCH = 0xa0000
};

#define IS_CBRANCH_OP(op)                                                                       \
    ((op) == OPCBRANCH || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f &&   \
                           (op) != 0x6ae && (op) != 0x6af))
#define IS_CBRANCH(t) ((t)->field_3c || IS_CBRANCH_OP((unsigned long)(t)->opcode))

void __fastcall FgMergeBlock(tagFUNC *, tagBLOCK *, tagBLOCK *);
tagBLOCK *__fastcall FgInsertAirlockBlock(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *);
tagBLOCK *__fastcall FgInsertSafeAirlockBlock2(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *, tagBLOCK **);

// @ 0x1016b3f0 open 88% regalloc: full body reconstructed from the 2005 fgopt.c source; the original is a profiled build
// (TLS base cached in edi, rare blocks moved to 0x1029d228) and ours picks other registers, block order, and an extra
// push for the safe-airlock call
void __fastcall FgEarlyTailDup(tagFUNC *f)
{
    char *state = &tls_8;
    __assume(state != 0);
    if (*(int *)&state[0xdd08] == 0)
        return;
    tagBLOCK *retb = f->graph->last->prev;
    Tuple *lab = Tuple::FindPrevLabelOrInstrBB(f->graph->last->last);
    if (lab != 0) {
        for (BranchRef *r = (BranchRef *)lab->src; r != 0; r = r->next)
            if (r->branch->opcode != OPCBRANCH)
                return;
    }
    Tuple *t = Tuple::FindNextLabelOrInstrBB(retb->first);
    if (t == 0)
        return;
    if (t->kind != KIND_LABEL)
        return;
    if ((1 << Tuple::FindPrevLabelOrInstrBB(retb->last)->kind) & KMASK_BRANCH_SWITCH)
        return;
    while (t->kind == KIND_LABEL)
        t = t->next;
    int n = 0;                      // instructions in the code to copy
    Tuple *scan = t;
    while (scan->kind != KIND_BLOCK) {
        if (scan->kind == KIND_CALL
            || (scan->kind == KIND_TUPLIST && scan->opcode == OPASM)
            || (*(int *)&state[0x1073c] != 0 && scan->kind == KIND_PRAGMA && scan->opcode == OPPROBE))
            return;
        if ((scan->flags & TUPLE_IS_INSTR) && scan->opcode != OPSIDEEFFECT)
            n++;
        scan = scan->next;
    }
    if (n > (*(int *)&state[0xdd08] != 0) + 1)
        return;
    // empty predecessor blocks are merged away first
    for (tagARC *e = retb->preds; e != 0; e = e->nextPred) {
        tagBLOCK *sb = e->source;
        if (sb->first->next == sb->last)
            FgMergeBlock(f, sb, retb);
    }
    int npreds = 0;
    for (tagARC *e = retb->preds; e != 0; e = e->nextPred) {
        tagBLOCK *sb = e->source;
        Tuple *l = Tuple::FindPrevLabelOrInstrBB(sb->last);
        if (l != 0) {
            if ((l->flags & 8) || l->kind == 0x13)
                return;
        }
        sb->flags &= ~1u;
        npreds++;
    }
    int limit = (*(int *)&state[0xdd08] != 0) + 1;
    if (npreds * n > limit * 4)
        return;
    // cut the code [t .. before the block's last tuple] out as a list
    Tuple *lastT = retb->last->prev;
    t->prev->next = lastT;
    lastT->prev->next = 0;
    lastT->prev = t->prev;
    t->prev = 0;
    for (;;) {
        tagBLOCK *sb;
        Tuple *l;
        Tuple *at;
        Tuple *copy;

        tagARC *e = retb->preds;
        while (e != 0 && (e->source->flags & 1))
            e = e->nextPred;
        if (e == 0)
            return;
        sb = e->source;
        l = Tuple::FindPrevLabelOrInstrBB(sb->last);
        if (sb == retb->prev) {
            if (l != 0 && l->kind == KIND_BRANCH && IS_CBRANCH(l))
                sb = FgInsertAirlockBlock(f, e, sb, retb);
            at = sb->last->prev;
        } else if (l != 0 && l->kind == KIND_BRANCH && !IS_CBRANCH(l)) {
            at = l->prev;
        } else {
            tagBLOCK *ab = FgInsertSafeAirlockBlock2(f, e, sb, retb, 0);
            sb = ab;
            at = ab->first->next;
            if (at->kind != KIND_LABEL)
                at = at->prev;
        }
        npreds--;
        copy = (npreds != 0) ? Tuple::CopyUniqueList(t, 0) : t;
        Tuple::InsertListAfter(at, copy, 0);
        sb->flags |= 1;
    }
}
