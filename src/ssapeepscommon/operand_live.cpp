#include "flowblocks.h"

int ItfPartialInterf(Tuple *, Tuple *);
int ItfTotalInterf(Tuple *, Tuple *);
extern __declspec(thread) char tls_8[];

// Keep the per-thread state address distinct from the current function load.
static __forceinline tagFUNC *CurrentFunction()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(tagFUNC **)(state + 0xdcc4);
}

// @ 0x100e5300 open 95% schedule: the build loads the limit into edi instead of eax and tests the first operand list at its latch
int PpSsaOperandTupleIsLive(Tuple *t, Tuple *other)
{
    Tuple *p = t->next;
    Tuple *limit = CurrentFunction()->graph->last->last->next;
    unsigned steps = 0;
    while (p != limit) {
        if (p->kind == KIND_BLOCK)
            return 0;
        if (p->flags & TUPLE_IS_INSTR) {
            for (Tuple *q = p->src; q; q = q->next)
                if (ItfPartialInterf(q, other))
                    return 0;
            for (Tuple *q = p->dst; q; q = q->next)
                if (ItfTotalInterf(q, other))
                    return 1;
        }
        if (++steps > 30)
            return 0;
        p = p->next;
    }
    return 0;
}
