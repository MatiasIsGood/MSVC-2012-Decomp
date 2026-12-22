// Volatile source replacement in tuple.obj.
#include "operand_lists.h"

struct VolatileTls {
    char pad[0xec30];
    int enabled;
};
extern __declspec(thread) VolatileTls tls_8;

// @ 0x101a24d0 forced 0,1,2,5,3,4
Tuple *Tuple::ReplaceSrcVolatile(Tuple *t, Tuple *old, int wasVolatile, Tuple *src, int)
{
    ReplaceSrc(t, old, src);
    VolatileTls *state = &tls_8;
    __assume(state != 0);
    if (state->enabled) {
        if (!wasVolatile)
            AddVolatilePAS(t, 0, AppendDstSymSet);
        else if (!HasVolatile(t))
            RemoveVolatilePASes(t, 0);
    }
    return src;
}
