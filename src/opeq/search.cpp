// Look for an "and" of two operands that is equivalent to a given leaf.
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x101a4720 forced 0,4,9,5,6,8,7,10,1,2,3; frame align on
Tuple *__fastcall OpeqSearchForAndOfOpr(Tuple *t, Tuple *b)
{
    if (t->opcode == 0x531) {
        if (Tuple::CmpLeafs(t->src, b) == 0 && t->src->next->kind == 7)
            return t;
    }
    for (Tuple *p = t->src; p; p = p->next) {
        if (((1u << p->kind) & 6) != 0) {
            Tuple *x = (Tuple *)p->sym;
            if (x->prev) {
                _ReadWriteBarrier(); // Reload the definition only on the recursive path.
                Tuple *r = OpeqSearchForAndOfOpr((Tuple *)x->prev, b);
                if (r) return r;
            }
        }
    }
    return 0;
}
