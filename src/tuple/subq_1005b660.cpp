// Whether a tuple has side effects, by tuple kind.
#include "tuple.h"

// @ 0x1005b660 open 3% partial: only the kind switch head and the operand-flag test are reproduced; the per-kind side-effect cases are not
unsigned char __fastcall Tuple::QuerySideEffectHelper(Tuple *t, unsigned char kind)
{
    switch (t->kind) {
    case KIND_REG:
    case KIND_PAS:
        break;
    default:
        if (t->operandFlags & 0x2100)
            return 1;
        break;
    }
    (void)kind;
    return 0;
}
