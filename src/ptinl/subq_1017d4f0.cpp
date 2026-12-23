// @ 0x1017d4f0 open 89% regalloc: the original keeps l->kind in cl and reuses it for the reg kind test, and its rare blocks (adjust, kind 3/6) are split to the cold area
// PtInCodeMotionCandTree from ptinl.obj: the source tree of t has no side effects, calls or
// volatile reads, and at most one local is read (seen counts them).
#include "tuple.h"

// The symbol fields this walk reads (see ptinl/motion.cpp): its kind at 8, its definition at 0x18.
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *equiv, *nextEquiv;
    int field_14;
    Tuple *definition;
};

int __fastcall PtInlCodeMotionCandTree(Tuple *t, unsigned long *seen)
{
    Tuple *l;
    if (t->kind == 0xe || t->kind == 0x12)
        return 0;
    if (Tuple::QuerySideEffectHelper(t, 1) != 0)
        return 0;
    for (l = t->src; l != 0; l = l->next) {
        if (l->kind == KIND_REG && l->reg != 0 && l->reg->kind == 1)
            return 0;
        if (((1 << l->kind) & 6) != 0 && l->sym->definition != 0
            && PtInlCodeMotionCandTree(l->sym->definition, seen) == 0)
            return 0;
        if (((1 << l->kind) & 0x60) != 0 && l->parameters != 0 && l->parameters->opcode == 5) {
            tagSYM *s = l->parameters->sym;
            if (s->kind != 4 && s->kind != 5 && s->kind != 3 && s->kind != 6)
                ;
            else
                return 0;
        }
        if (l->kind == 2) {
            tagSYM *s = l->sym;
            if (s->kind == 4 || s->kind == 5 || s->kind == 3 || s->kind == 6) {
                unsigned long prev = (*seen)++;
                if (prev > 0)
                    return 0;
            }
        }
    }
    return 1;
}
