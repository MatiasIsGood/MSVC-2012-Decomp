// What the factoring pass may work on.
#include "tuple.h"

// Whether the chain of t's sources holds a tuple of the opcode: a tuple of opcode 0x4f6 stands for its own
// source, which is looked at in its place. The third argument is not read.
// @ 0x101983c0 forced 0,5,6,1,3,4,8,9,7,2
int __fastcall FactIsCandidate(Tuple *t, unsigned long opcode, unsigned long flags)
{
    for (Tuple *e = t->src; e; e = e->next) {
        if (e->opcode == 0x4f6)
            e = e->src;
        if (e->opcode == opcode)
            return 1;
    }
    return 0;
}
