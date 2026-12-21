#include "tuple.h"

Tuple *BreakCallSDSU(Tuple *);
Tuple *BreakIntrinsicSDSU(Tuple *);
void BreakSrcSDSU(Tuple *);
void BreakSDSUList(Tuple *);

// @ 0x101c5670 forced frame align pad
Tuple *BreakSDSU(Tuple *t)
{
    Tuple *result = t;
    if (t->kind == 0xe)
        result = BreakCallSDSU(t);
    else if (t->kind == 0x12)
        result = BreakIntrinsicSDSU(t);
    else if (t->flags & 1)
        BreakSrcSDSU(t);
    BreakSDSUList(t);
    return result;
}
