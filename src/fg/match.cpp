// Matching two simple instructions for machine description.
#include "tuple.h"

// @ 0x101c2000 forced frame align pad
bool __fastcall FgMdMatchSimpleInstrs(Tuple *a, Tuple *b)
{
    unsigned short ax = *(unsigned short *)&a->type.bits ^ *(unsigned short *)&b->type.bits;
    if (!(ax & 0xfff)) {
        if (Tuple::LeafListsAreEquivalent(a->dst, b->dst)) {
            if (Tuple::LeafListsAreEquivalent(a->src, b->src))
                return true;
        }
    }
    return false;
}
