// @ 0x1017d4f0 open 90%
// Whether the source tree of a tuple is safe to hoist: no calls or side
// effects, no volatile reads, and at most one local read.
#include "tuple.h"

// Kinds as the compares in the original show them; the 2005 source names them
// TK_REG, TK_SYM, TK_CALL and SK_TMP/SK_AUTO/SK_PARAM/SK_TA.
enum TupleKind { TK_REG = 1, TK_SYM = 2, TK_CALL = 0xe, TK_CALL2 = 0x12 };
enum SymKind { SK_TMP = 5, SK_AUTO = 4, SK_PARAM = 3, SK_TA = 6 };

// A symbol as this code reads it: its kind at +8 and its defining tuple at +0x18.
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *definition;
};

int __fastcall PtInlCodeMotionCandTree(Tuple *t, unsigned long *seen)
{
    Tuple *l;
    if (t->kind == TK_CALL || t->kind == TK_CALL2)
        return 0;
    if (Tuple::QuerySideEffectHelper(t, 1) != 0)
        return 0;
    for (l = t->src; l != 0; l = l->next) {
        if (l->kind == TK_REG && l->reg != 0 && l->reg->kind == 1)
            return 0;
        if (((1 << l->kind) & 6) != 0 && l->sym->definition != 0
            && PtInlCodeMotionCandTree(l->sym->definition, seen) == 0)
            return 0;
        if (((1 << l->kind) & 0x60) != 0 && l->src != 0 && l->src->kind == TK_SYM) {
            tagSYM *s = l->src->sym;
            if (s->kind == SK_TMP || s->kind == SK_AUTO || s->kind == SK_PARAM || s->kind == SK_TA)
                return 0;
        }
        if (l->kind == TK_SYM) {
            tagSYM *s = l->sym;
            if (s->kind == SK_TMP || s->kind == SK_AUTO || s->kind == SK_PARAM || s->kind == SK_TA) {
                unsigned long prev = (*seen)++;
                if (prev > 0)
                    return 0;
            }
        }
    }
    return 1;
}
