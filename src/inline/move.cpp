// Moving expressions between tuples during inlining.
#include "fleet/tuple_s012.h"

extern Tuple *__fastcall MoveExpr(Tuple *t, int n);

// @ 0x101a3290 forced reg _a$1 esi
Tuple *__fastcall MoveExprTuple(Tuple *a, Tuple *b, int c)
{
    Tuple *result = b;
    if ((1 << a->kind) & 6) {
        Tuple *x = *(Tuple **)((char *)a->field_24 + 0x18);
        if (x) {
            Tuple::Unlink(x);
            *(short *)((char *)x + 0x24) += (short)c;
            Tuple::InsertBefore(b, x);
            result = MoveExpr(x, c);
        }
    }
    return result;
}
