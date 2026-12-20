// Rewriting unfoldable comparisons.
#include "globopt.h"

extern TupleType g_103e7904;
void LoptRewriteAddAsLEA(Tuple *t, tagSYM *sym);

struct tagGOPTLIST {
    Tuple *field_0;
    Tuple *field_4;
    unsigned char rest[0x18];
};

// @ 0x101c2e60 forced frame align pad
void LoptRewriteUnfoldableCmp(Tuple *t, Tuple *a, tagGOPTLIST *list)
{
    Tuple *src = t->src;
    Tuple *r = Tuple::MakeHshBinary(0x52c, src->type, src, Tuple::MakeIntConst(g_103e7904, 0), Tuple::InsertBefore, t);
    Tuple::ReplaceSrc(t, src, r->dst);
    list->field_4 = r;
    LoptRewriteAddAsLEA(r, (tagSYM *)a->field_24);
}
