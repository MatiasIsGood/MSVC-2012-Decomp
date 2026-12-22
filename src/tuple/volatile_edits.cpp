// build: ltcg /Ob1
#include "operand_lists.h"

extern __declspec(thread) int tls_ec38;

// @ 0x1004d0b0 open 94% other: forcing layout 0,1,3,4,2 and speed off leaves only the linked TLS displacement (0x80 vs 0xec38)
Tuple *Tuple::ReplaceSrcMemOpt(Tuple *t, Tuple *old, Tuple *src)
{
    if (tls_ec38) {
        int wasVolatile = ReadsVolatile(old);
        int isVolatile = ReadsVolatile(src);
        if (isVolatile ^ wasVolatile)
            return ReplaceSrcVolatile(t, old, wasVolatile, src, isVolatile);
    }
    Tuple *replacement = ReplaceAndUnlinkSrc(t, old, src);
    Free(old);
    return replacement;
}
