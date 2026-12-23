// Across each instruction, check writes against both lists and reads against writes.
#include "internal.h"

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// @ 0x100dd090 forced 0,1,2,3,4,5,6,7,8,14,23,24,16,17,18,19,20,21,22,10,11,12,13,25,26,27,28,29,9,15; speed off; counts entry=1000 bi@1.0=0:0:0 fill; copyprop L18#2 off
int __fastcall ItfMovableInRange(Tuple *first, Tuple *last, Tuple *other)
{
    Tuple *end = last->next;
    for (Tuple *t = first; t != end; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            for (Tuple *d = t->dst; d; d = d->next) {
                for (Tuple *s = other->src; s; s = s->next)
                    if (ItfPartialInterf(d, s))
                        return 0;
                for (Tuple *s = other->dst; s; s = s->next)
                    if (ItfPartialInterf(d, s))
                        return 0;
            }
            Tuple *reads = t->src;
            if (!reads)
                continue;
            Tuple *writes = other->dst;
            for (Tuple *s = reads; s; s = s->next)
                for (Tuple *d = writes; d; d = d->next)
                    if (ItfPartialInterf(s, d))
                        return 0;
        }
    }
    return 1;
}
