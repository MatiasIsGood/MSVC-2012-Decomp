// SSA peephole on a move.
#include "tuple.h"

// @ 0x10076630 open 2% partial: only the source kind/register checks are reproduced; the move folding rewrites are not
int __fastcall PpSsaMov(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    if (src->kind != 1)
        return 0;
    if (!src->reg)
        return 0;
    *out = t;
    return 1;
}
