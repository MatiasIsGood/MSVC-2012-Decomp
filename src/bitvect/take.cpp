// build: /O2
#include "storage.h"

struct ThreadState {
    char field_0[0x5c0];
    tagBV *vectors[47];
};
extern __declspec(thread) ThreadState tls_8;

static __forceinline ThreadState *getState()
{
    ThreadState *s = &tls_8;
    __assume(s != 0);
    return s;
}

// @ 0x10126710 exact
tagBV *BvAllocPbv(tagMEMPOOL pool)
{
    tagBV *bv = getState()->vectors[pool];
    if (!bv)
        return (tagBV *)getmem(pool, sizeof(tagBV));
    getState()->vectors[pool] = bv->nextFree;
    bv->head = 0;
    return bv;
}
