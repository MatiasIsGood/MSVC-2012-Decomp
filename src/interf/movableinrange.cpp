// Across each instruction, check writes against both lists and reads against writes.
#include "internal.h"

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// @ 0x100dd090 open 100% frame: the build saves end at -4 and writes at -8. The original reverses those slots and tests the destination cursor in ebx instead of eax.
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
