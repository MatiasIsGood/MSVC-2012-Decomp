// Simple constant folding: visit every instruction of every block and fold the
// expressions whose value a pass has recorded in the thread-local scratch cell.
#include "tuple.h"

extern __declspec(thread) Tuple *tls_de40;
extern __declspec(thread) unsigned char tls_de50;

Tuple *__fastcall GoptConstantFold(Tuple *t, tagBLOCK *blk, tagFUNC *func);
void __fastcall GoptRebuildFlowGraph(tagFUNC *func, unsigned char rebuild);

struct tagBLOCK {
    tagBLOCK *next;
    void *field_4;
    void *incoming;
    void *outgoing;
    char field_10[8];
    unsigned flags18;
    Tuple *marker;                              // first instruction of the block
    Tuple *last;                                // sentinel just past the last
};

struct tagFUNC {
    char pad[8];
    struct { tagBLOCK *first; } *graph;
};

// @ 0x10061080 open 78% regalloc: next occupies ebx throughout the inner loop; the original spills next at -0xc and reloads end into ebx, but forcing end there displaces next even before the loop
void __fastcall GoptSimpleConstantFoldFunc(tagFUNC *func)
{
    tagBLOCK *next;
    for (tagBLOCK *blk = func->graph->first; blk; blk = next) {
        next = blk->next;
        if (blk->flags18 & 0x2000000)
            continue;
        Tuple *end = blk->last;
        Tuple *t = blk->marker->next;
        while (t != end) {
            tls_de40 = t->next;
            unsigned char kind = t->kind;
            if (kind == 0xc) {
                GoptConstantFold(t, blk, func);
            } else if (kind == 0x12 || (t->opcode == 0x550 && t->src->kind == 7)) {
                GoptRebuildFlowGraph(func, 0);
                return;
            }
            t = tls_de40;
        }
    }
    if (tls_de50)
        GoptRebuildFlowGraph(func, 0);
}
