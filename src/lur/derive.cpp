// Deriving the final value of a loop-carried variable (lur.obj).
#include "tuple.h"

struct tagLOOP;

Tuple *__fastcall LurDemandDrivenConstProp(Tuple *t, __int64 *a, int *b);

// @ 0x10089ee0 forced 0,2,3,4,1; frame align pad
Tuple *__fastcall LurDeriveFinal(tagLOOP *loop, Tuple *t, __int64 *a, int *b)
{
    Tuple *__restrict input = t; // The kind test can precede both output stores.
    *a = 0;
    *b = 0;
    if (input->kind == 7) {
        *a = *(__int64 *)&input->field_28;
        *b = 1;
        return t;
    }
    Tuple *derived = LurDemandDrivenConstProp(t, a, b);
    return derived ? derived : t;
}
