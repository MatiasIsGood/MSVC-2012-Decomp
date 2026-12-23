// Marking (flag 1) the blocks reachable from blk that belong to the inlinee,
// following fall-through-like gotos to 'G' labels into the next block.
#include "tuple.h"
#include "sym.h"

struct tagSYM;

struct tagBLOCK;

struct GREDGE {
    GREDGE *next_succ;         // 0x0
    char field_4[8];
    tagBLOCK *dst;             // 0xc
};

struct tagBLOCK {
    tagBLOCK *next;            // 0x0
    char field_4[8];
    GREDGE *succs;             // 0xc
    char field_10[8];
    int flags;                 // 0x18
    char field_1c[4];
    Tuple *end;                // 0x20
};

struct tagFG {
    tagBLOCK *first;           // 0x0
};

struct tagFUNC {
    char field_0[8];
    tagFG *fg;                 // 0x8
};

struct InlState {
    char pad_0[0xe4];
    int field_e4;              // 0xe4
};

extern __declspec(thread) int tls_dd30;     // FromInlining
extern __declspec(thread) InlState *tls_dccc;

void __fastcall PtInlDoInlineeClosure(tagFUNC *f, tagBLOCK *blk);

// @ 0x1017e2c0 open 84% regalloc: the TLS base is loaded once at entry in the original (edx) and the branch/succ walk has different register homes; several rare blocks are placed out of line by the profile
void __fastcall PtInlDoInlineeClosure(tagFUNC *f, tagBLOCK *blk)
{
    if (blk == 0)
        return;
    for (;;) {
        if ((blk->flags & 1) != 0 || ((blk->flags & 2) != 0 && blk != f->fg->first->next))
            return;
        blk->flags |= 1;
        for (GREDGE *e = blk->succs; e != 0; e = e->next_succ)
            PtInlDoInlineeClosure(f, e->dst);
        Tuple *last = blk->end->prev;
        if (tls_dd30 == 0)
            return;
        if (tls_dccc->field_e4 & 0x10000000)
            return;
        if (last->kind != 0x11 || last->field_3c != 0)
            return;
        if (last->opcode == 0x54d)
            return;
        if (last->opcode > 0x5bb &&
            !(last->opcode >= 0x71d || last->opcode == 0x627 || last->opcode == 0x63f ||
              last->opcode == 0x6ae || last->opcode == 0x6af))
            return;
        if (last->src->kind != 4)
            return;
        if (last->src->sym->field_35[0] != 0x47)
            return;
        blk = blk->next;
        if (blk == 0)
            return;
    }
}
