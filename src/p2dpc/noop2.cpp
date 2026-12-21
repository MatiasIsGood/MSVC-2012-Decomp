#include "fleet/p2dpc_s016.h"

// @ 0x10227cd0 open regalloc: the original uses edi for `this` and esi for the result; the build keeps `this` in esi

extern "C" void *__fastcall sub_102342d0();

template <int N>
int DPCCodeEmitter::GenNoOp(unsigned int a, const ptrInfo &pi, Tuple *t, unsigned int b,
                            BASE_TYPE_ID_TYPE type, unsigned int c)
{
    int r = 0;
    void *p = *(void **)((char *)sub_102342d0() + 0x8c);
    unsigned int eq = *(unsigned int *)((char *)p + 0x38);
    if (a != eq) {
        if (a > *(unsigned int *)((char *)this + 0xd8)) {
            unsigned sa = GetSymHLSLSize(*(void **)((char *)t + 0x20));
            unsigned ta = GetTupHLSLSize(t);
            r = sa < ta;
        } else if (*(unsigned int *)t != 0 && *(unsigned int *)((char *)t + 4) == 0) {
            r = 0;
        } else {
            r = 1;
        }
    }
    return r;
}

template int DPCCodeEmitter::GenNoOp<2>(unsigned int, const ptrInfo &, Tuple *, unsigned int, BASE_TYPE_ID_TYPE, unsigned int);
