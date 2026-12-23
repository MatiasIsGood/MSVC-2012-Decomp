// Global optimisation pass over a function's tuples (GS = global size/speed optimiser).
// build: /GS
#include "tuple.h"

struct FlowGraphBlock { char pad[0x1c]; Tuple *firstTuple; };
struct FlowGraph { FlowGraphBlock *firstBlock; };
struct tagFUNC {
    void *entry;
    int field_4;
    FlowGraph *flowGraph;
    char pad_c[0xe6 - 0xc];
    unsigned char field_e6;
};
struct ThreadState {
    char pad_0[0xdcf4];
    int optimizing;              // 0xdcf4
    char pad_dcf8[0x123f4 - 0xdcf8];
    int field_123f4;             // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;
extern int FWvmSafe;
enum tagMEMPOOL { MP_6 = 6 };
tagBV *BvAllocPbv(tagMEMPOOL);

// @ 0x1005f3f0 open 8% partial: entry guards and the formal count only; the optimiser body is not reconstructed
void __fastcall GSOpt(tagFUNC *func, int flag)
{
    int n = 0;

    if (func->field_e6 & 1)
        return;
    if (tls_0.optimizing == 0)
        return;
    if (FWvmSafe != 0)
        return;
    if (tls_0.field_123f4 != 0)
        return;
    Tuple *entryT = Tuple::FindNext(func->flowGraph->firstBlock->firstTuple, 0x17);
    for (Tuple *t = entryT->parameters; t; t = t->next)
        n++;
    if (n >= 0x1f)
        return;
    tagBV *bv = BvAllocPbv(MP_6);
}
