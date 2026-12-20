// build: ltcg /Ob1
#include "search_types.h"

// @ 0x1015d6d0 open 94% inline: LTCG drops both unused volatility arguments but links the TLS variable at a different displacement
Tuple *Tuple::ReplaceDstMemOpt(Tuple *instr, Tuple *old, Tuple *dst)
{
    if (tls_ec38) {
        int wasVolatile = ReadsVolatile(old);
        int isVolatile = ReadsVolatile(dst);
        if (wasVolatile || isVolatile)
            return ReplaceDstVolatile(instr, old, wasVolatile, dst, isVolatile);
    }
    return ReplaceDst(instr, old, dst);
}

// The callee checks volatility itself, so the two integer arguments are dead.
Tuple *Tuple::ReplaceDstVolatile(Tuple *instr, Tuple *old, int, Tuple *dst, int)
{
    if (tls_ec38) {
        int before = HasVolatile(old);
        int after = HasVolatile(dst);
        ReplaceDst(instr, old, dst);
        if (HasVolatile(instr)) {
            if (after)
                AddVolatilePAS(instr, 0, AppendSrcSymSet);
            else
                RemoveVolatilePASes(instr, 1);
            AddVolatilePAS(instr, 0, AppendDstSymSet);
        } else {
            RemoveVolatilePASes(instr, 0);
            if (before)
                RemoveVolatilePASes(instr, 1);
        }
    } else {
        ReplaceDst(instr, old, dst);
    }
    return dst;
}
