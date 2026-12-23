// Whether a definition move can be deleted, SSA peepholes.
#include "tuple.h"

extern int __fastcall ItfPartialInterf(Tuple *dst, Tuple *src);

// @ 0x10080f40 forced copyprop L9#2 off
int __fastcall PpCanDeleteDefMov(Tuple *t, Tuple *b)
{
    for (Tuple *a = t; a != b; a = a->next) {
        if (!(a->flags & TUPLE_IS_INSTR))
            return 0;
        Tuple *d = a->dst;
        if (d) {
            Tuple *src = t->src;
            for (; d; d = d->next)
                for (Tuple *s = src; s; s = s->next)
                    if (ItfPartialInterf(d, s))
                        return 0;
        }
    }
    return 1;
}
