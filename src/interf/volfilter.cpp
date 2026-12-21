// Whether an instruction tuple has a volatile source or destination.
#include "tuple.h"

typedef int (__fastcall *VolFilter)(Tuple *, Tuple *);

// @ 0x100e4d70 forced 0,7,12,13,1,2,4,5,6,3/8,9,10,11
int __fastcall ItfInterfVolatileFilter(Tuple *a, Tuple *b, Tuple *c, Tuple *d, VolFilter filter)
{
    unsigned mask = 0x100;
    if (a->kind == 0xb && (a->operandFlags & mask) &&
        (c->kind != 0xb || !(c->operandFlags & mask))) {
        if (!Tuple::HasVolatileSrc(b))
            return 0;
    } else if (c->kind == 0xb && (c->operandFlags & mask) &&
               (a->kind != 0xb || !(a->operandFlags & mask))) {
        if (!Tuple::HasVolatileDst(d))
            return 0;
    }
    return filter(a, c);
}
