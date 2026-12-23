// A destination kills either the operand itself or one of the sources of a tuple.
#include "internal.h"

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// Whether the kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
// @ 0x100dcfd0 forced 0,2,3,10,11,4,5,8,9,6,7,13,24,14,15,16,17,18,19,20,21,22,23,12,26,25,1; copyprop L23#2 off
int __fastcall ItfKilledInRange(Tuple *first, Tuple *last, Tuple *other)
{
    if (!other)
        other = first;

    if (In(other->kind, 0xffe)) {
        Tuple *end = last->next;
        for (Tuple *t = first; t != end; t = t->next) {
            if (t->flags & TUPLE_IS_INSTR) {
                for (Tuple *d = t->dst; d; d = d->next)
                    if (ItfPartialInterf(d, other))
                        return 1;
            }
        }
    } else {
        Tuple *end = last->next;
        for (Tuple *t = first; t != end; t = t->next) {
            if (t->flags & TUPLE_IS_INSTR) {
                Tuple *d = t->dst;
                if (!d)
                    continue;
                Tuple *sources = other->src;
                for (; d; d = d->next)
                    for (Tuple *s = sources; s; s = s->next)
                        if (ItfPartialInterf(d, s))
                            return 1;
            }
        }
    }
    return 0;
}
