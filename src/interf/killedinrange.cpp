// A destination kills either the operand itself or one of the sources of a tuple.
#include "internal.h"

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// @ 0x100dcfd0 open 94% regalloc: the build keeps other in ebx. The original reloads it into edx after each interference call and keeps the source cursor in ebx.
int __fastcall ItfKilledInRange(Tuple *first, Tuple *last, Tuple *other)
{
    if (!other)
        other = first;

    if ((1u << (other->kind & 31)) & 0xffe) {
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
                Tuple *writes = t->dst;
                if (!writes)
                    continue;
                Tuple *sources = other->src;
                for (Tuple *d = writes; d; d = d->next)
                    for (Tuple *s = sources; s; s = s->next)
                        if (ItfPartialInterf(d, s))
                            return 1;
            }
        }
    }
    return 0;
}
