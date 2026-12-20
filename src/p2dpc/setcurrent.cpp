#include "fleet/p2dpc_s016.h"

extern "C" void *__fastcall sub_102342d0();
int __fastcall IsDPDebugInfoGenerationEnabled();

struct TupleToHLSLCodeSegLocMap {
    void __thiscall StartTuple(Tuple *t, unsigned a, short b, unsigned c, unsigned d);
};

// @ 0x10236cd0 open 93% regalloc: the original saves `this` with push ecx / pop ecx around a call; the build keeps it in a register throughout
void DPCCodeEmitter::SetCurrentTuple(Tuple *t)
{
    if (t) {
        void *st = sub_102342d0();
        if (t != *(Tuple **)((char *)st + 0x84))
            current = t;
        if (IsDPDebugInfoGenerationEnabled()) {
            DPCCodeEmitter *self = this;
            ((TupleToHLSLCodeSegLocMap *)self->fc)->StartTuple(t, self->c8, self->d0, self->cc, self->d4);
        }
    }
}
