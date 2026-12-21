// Find the best induction variable for a use in a loop.
#include "globopt.h"

struct tagLOOP;

struct _induct {
    tagSYM *sym;                                // +0
    char pad_4[0xc];
    _induct *next;                              // +0x10
};

_induct *__fastcall LoptFindNextIV(tagLOOP *loop, _induct *prev, tagSYM *sym,
                                   Tuple **probe, TupleType type, int a5, int a6);

// @ 0x1015b320 forced 0,1,7,2,3,5,6,4; conv ?LoptFindNextIV@@YIPAU_induct@@PAUtagLOOP@@PAU1@PAUtagSYM@@PAPAVTuple@@VTupleType@@HH@Z dead=1; frame align pad
_induct *LoptFindBestIV(tagSYM *sym, Tuple *t, tagLOOP *loop, TupleType type, int a5, int a6)
{
    Tuple *probe = t;
    _induct *best = LoptFindNextIV(loop, 0, sym, &probe, type, a5, a6);
    if (!best)
        return 0;
    _induct *cur = best;
    do {
        _induct *next = LoptFindNextIV(loop, cur, cur->sym, &probe, type, a5, a6);
        if (next)
            cur->next = next;
        cur = next;
    } while (cur);
    return best;
}
