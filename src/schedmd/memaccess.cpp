// Whether a tuple has an operand that touches memory, for the throughput and stall models.
#include "tuple.h"

// `which` enables the destination scan, `scanSrc` the source scan.
// A kind of 6, 3, 4 or 2 denotes an operand that reads or writes memory.
// @ 0x100e4d10 forced 0,1,8,9,10,15,16,17,2,3,4,5,6,7,12,13,14,18,11; counts entry=1000 bi@5.0=0:0:0 bi@25.0=0:0:0 fill; speed off; shrinkwrap off
int __fastcall SchmdHasMemoryAccesses(Tuple *t, int which, int scanSrc)
{
    if (which) {
        for (Tuple *e = t->dst; e; e = e->next) {
            unsigned char kind = e->kind;
            if (kind == 6 || ((1u << kind) & 0x18) || kind == 2)
                return 1;
        }
    }
    if (!scanSrc)
        return 0;
    for (Tuple *e = t->src; e; e = e->next) {
        unsigned char kind = e->kind;
        if (kind == 6 || ((1u << kind) & 0x18) || kind == 2)
            return 1;
    }
    return 0;
}
