// @ 0x1017e2c0 open 88%
// PtInlDoInlineeClosure from ptinl.obj: mark (flag 1) the blocks reachable from blk that belong to
// the inlinee, following fall-through-like gotos to 'G' labels into the next block.
// The shape follows the 2005 reference source (MSVC-2005-Decomp c2/ptinl.c) with the 2012
// field offsets and opcode ranges from this binary.
#include "tuple.h"

struct tagARC {
    tagARC *nextOutgoing;                   // 0x00
    tagARC *nextIncoming;                   // 0x04
    tagBLOCK *source;                       // 0x08
    tagBLOCK *sink;                         // 0x0c
};
struct tagBLOCK {
    tagBLOCK *next;                         // 0x00
    tagBLOCK *prev;                         // 0x04
    tagARC *incoming;                       // 0x08
    tagARC *outgoing;                       // 0x0c
    char field_10[8];                       // 0x10
    unsigned flags;                         // 0x18
    Tuple *first;                           // 0x1c
    Tuple *end;                             // 0x20
};
struct FlowGraph { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;                       // 0x08
    char field_c[0xd8];
    unsigned flags, flags2;                 // 0xe4, 0xe8
};
struct InlineState {
    char field_0[0xdd28];
    int field_dd28;                         // whether the inlinee stream is being processed
};
extern __declspec(thread) InlineState tls_8;      // at TLS offset 8
extern __declspec(thread) tagFUNC *tls_dccc;      // the function being compiled

struct tagSYM {
    char field_0[0x35];
    unsigned char field_35;                            // subcls
};

enum { TK_BRANCH = 0x11, TK_CODEADDR = 4 };

// a TK_BRANCH that is not a plain jump (has condition setters, is OPJCC-like or a machine conditional)
#define PTINL_COND_BRANCH(t) ((t)->field_3c != 0 || (t)->opcode == 0x54d \
    || ((t)->opcode > 0x5bb && (t)->opcode < 0x71d && (t)->opcode != 0x627 \
        && (t)->opcode != 0x63f && (t)->opcode != 0x6ae && (t)->opcode != 0x6af))

void __fastcall PtInlDoInlineeClosure(tagFUNC *f, tagBLOCK *blk)
{
    InlineState *state = &tls_8;
    while (blk != 0) {
        unsigned flags = blk->flags;
        if ((flags & 1) != 0)
            return;
        if ((flags & 2) != 0 && blk != f->graph->first->next)
            return;
        blk->flags = flags | 1;
        for (tagARC *e = blk->outgoing; e != 0; e = e->nextOutgoing)
            PtInlDoInlineeClosure(f, e->sink);
        Tuple *last = blk->end->prev;
        if (state->field_dd28 == 0)
            return;
        if ((tls_dccc->flags & 0x10000000) != 0)
            return;
        if (last->kind != TK_BRANCH || PTINL_COND_BRANCH(last))
            return;
        if (last->src->kind != TK_CODEADDR)
            return;
        if (last->src->sym->field_35 != 'G')
            return;
        blk = blk->next;
    }
}
