// RewriteFormals (inline.obj): after inlining, every formal (a symbol of class 5) that an instruction still uses as
// a source or a destination leaf is replaced through RewriteFormal, with Tuple::ReplaceSrc for a source and
// Tuple::ReplaceDst for a destination. A funclet's function (opcode 0x579) and the lists of an inlined call
// (opcodes 0x555 and 0x58d) are rewritten first.
#include "tuple.h"

struct Graph {
    struct Block *first;
};
struct Block {
    char field_0[0x1c];
    Tuple *first;
};
struct Handler {
    char field_0[0x34];
    tagFUNC *func;
};
struct Funclet {
    int field_0;
    Handler *handler;
};
struct tagFUNC {
    char field_0[8];
    Graph *graph;
};

struct tagSYM {
    char field_0[8];
    unsigned char field_8;                         // 5: a formal that was inlined
};

// RewriteFormal takes the replacing function as one returning an int, which Tuple::ReplaceSrc is not.
typedef int (*ReplaceFn)(Tuple *, Tuple *, Tuple *);
void __fastcall RewriteFormal(Tuple *t, Tuple *leaf, ReplaceFn replace);

// The bit of the leaf's kind in 0xc (the two symbol kinds), as a mask that is tested.
static __forceinline unsigned kindMask(Tuple *leaf)
{
    unsigned mask = (1u << leaf->kind) & 0xc;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100b99e0 open 87% regalloc: the original keeps the instruction in esi, each leaf in edx and the leaf that
// follows in edi; with `prio _t$1 first; reg _t$1 esi` the instruction is in esi, but the leaf stays in edi (the
// call's argument register makes `reg _leaf$1 edx` refuse it), so the leaf loops test the mask before the class and
// end in a jump of their own. The two calls of the inlined lists are in line where the original has one cold copy.
void __fastcall RewriteFormals(Tuple *t)
{
    for (; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->opcode == 0x555) {
            RewriteFormals(t->inlineList);
        } else if (t->opcode == 0x579) {
            tagFUNC *fn = ((Funclet *)t->field_3c)->handler->func;
            RewriteFormals(fn->graph->first->first);
            Tuple::ClearLinenumbers(fn->graph->first->first, 0);
        } else if (t->opcode == 0x58d) {
            RewriteFormals(t->inlineList);
        }
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (kindMask(leaf) && leaf->sym->field_8 == 5)
                RewriteFormal(t, leaf, (ReplaceFn)Tuple::ReplaceSrc);
        }
        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
            if (((1u << leaf->kind) & 0xc) && leaf->sym->field_8 == 5)
                RewriteFormal(t, leaf, (ReplaceFn)Tuple::ReplaceDst);
        }
    }
}
