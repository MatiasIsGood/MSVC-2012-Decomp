// Find the first instruction in the inclusive range with an interfering use.
// Only two indirect operands require the extra overlap check.
#include "tuple.h"

int __fastcall ItfPartialInterf(Tuple *, Tuple *);
int __fastcall PpSsaIndir1Overlaps2(Tuple *, Tuple *);

// @ 0x1019aac0 forced 0,1,4,6,7,8,9,5,2,3,10,12,11,13,14; counts entry=1000 fill bi@1.0=0:0:0; speed off
Tuple *__fastcall PpSsaUseInRange(Tuple *start, Tuple *last, Tuple *target)
{
    for (Tuple *a = start; a != last->next; a = a->next) {
        if (!(a->flags & TUPLE_IS_INSTR))
            continue;
        for (Tuple *src = a->src; src; src = src->next) {
            if (ItfPartialInterf(src, target) &&
                (target->kind != 6 || src->kind != 6 || PpSsaIndir1Overlaps2(src, target)))
                return a;
        }
    }
    return 0;
}
