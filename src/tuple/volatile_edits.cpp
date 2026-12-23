// build: ltcg /Ob1
#include "operand_lists.h"

// In this file's own link the thread state starts at +0x40.
struct ThreadState {
    char field_40[0xec38 - 0x40];
    int field_ec38;
};
extern __declspec(thread) ThreadState tls_40;

// @ 0x1004d0b0 forced 0,1,3,4,2; speed off; conv ?ReplaceSrcVolatile@Tuple@@SIPAV1@PAV1@0H0H@Z dead=4
Tuple *Tuple::ReplaceSrcMemOpt(Tuple *t, Tuple *old, Tuple *src)
{
    if (tls_40.field_ec38) {
        int wasVolatile = ReadsVolatile(old);
        int isVolatile = ReadsVolatile(src);
        if (isVolatile ^ wasVolatile)
            return ReplaceSrcVolatile(t, old, wasVolatile, src, isVolatile);
    }
    Tuple *replacement = ReplaceAndUnlinkSrc(t, old, src);
    Free(old);
    return replacement;
}
