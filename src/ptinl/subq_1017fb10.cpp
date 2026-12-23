// build: ltcg
// @ 0x1017fb10 open 92% regalloc: seenBv is kept in edi (the original reloads it from [ebp-4]), the opcode chain runs in ecx instead of eax, and the profile moves the dom-loop flag test and the opcode chain out of line
// PtInlFindInitialPartialInlineeAux: walks the single-successor chain from the entry
// block, estimating the instructions of the part to inline.
#include "tuple.h"

struct tagBV;
struct tagBLOCK;
struct tagGREDGE {
    tagGREDGE *next_succ;   // 0x00
    tagGREDGE *next_pred;   // 0x04
    tagBLOCK *src;          // 0x08
    tagBLOCK *dst;          // 0x0c
};
struct tagBLOCK {
    char field_0[8];
    tagGREDGE *preds;       // 0x08
    tagGREDGE *succs;       // 0x0c
    char field_10[8];
    int flags;              // 0x18
    Tuple *first;           // 0x1c
    Tuple *end;             // 0x20
    char field_24[0x9c - 0x24];
    tagBV *dom;             // 0x9c
    char field_a0[0xb8 - 0xa0];
    unsigned number;        // 0xb8
};
struct tagFLOWGRAPH {
    tagBLOCK *first, *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *field_8;
};

void BpComputeFlowgraphProbabilities(tagFUNC *);
unsigned char FbvTestBit(tagBV *, unsigned long);
void FbvSetBit(tagBV *, unsigned long);
int PtInlThwartedTup(tagFUNC *, Tuple *, int *);
unsigned PtInlEstInstrCount(Tuple *);
int PtInlFindInlineeTail(tagFUNC *, tagBLOCK *, int *);
int PtInlFindRmdrEntry(tagFUNC *);

// The conditional-branch opcodes of the managed-code tuples.
static __forceinline bool IsCondBranch(Tuple *t)
{
    unsigned op = t->opcode;
    if (t->field_3c != 0)
        return true;
    if (op == 0x54d)
        return true;
    if (op <= 0x5bb || op >= 0x71d)
        return false;
    return op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

int __fastcall PtInlFindInitialPartialInlineeAux(tagFUNC *f, tagBV *seenBv, int *out)
{
    tagBLOCK *b;
    unsigned est = 0;

    BpComputeFlowgraphProbabilities(f);
    b = f->field_8->first;
    *out = 0;
    while (b != 0) {
        Tuple *t;
        tagGREDGE *succ;
        if (FbvTestBit(seenBv, b->number))
            return 0;
        FbvSetBit(seenBv, b->number);
        for (t = b->first->next; t != b->end; t = t->next) {
            if (PtInlThwartedTup(f, t, out))
                return 0;
            if ((t->flags & 1) != 0 && (t->kind != 0x11 || IsCondBranch(t)) && t->kind != 0xf) {
                est += PtInlEstInstrCount(t);
                if (est > 10)
                    return 0;
            }
        }
        succ = b->succs;
        b->flags |= 1;
        if (succ == 0 || succ->next_succ != 0)
            break;
        b = succ->dst;
    }
    if (b != f->field_8->last && PtInlFindInlineeTail(f, b, out) != 0 && PtInlFindRmdrEntry(f) != 0) {
        for (tagGREDGE *e = b->preds; e != 0; e = e->next_pred) {
            tagBLOCK *src = e->src;
            if (FbvTestBit(src->dom, b->number) && (src->flags & 1) == 0)
                return 0;
        }
        return 1;
    }
    return 0;
}
