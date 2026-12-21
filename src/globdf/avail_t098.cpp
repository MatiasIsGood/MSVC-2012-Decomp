// Global data-flow: compute the gen/kill sets of a block for available expressions.
#include "globopt.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

void __fastcall GdfZeroGenKillForAvail();
void __fastcall GdfUpdateGenKillForAvail(Tuple *t);

struct AvailState {
    char pad_0[0xdd64];
    void *field_dd64, *field_dd68, *field_dd6c;
};
extern __declspec(thread) AvailState tls_0;

struct BlockExt {
    char pad_0[0x44];
    void *field_44;
    void *field_48;
    void *field_4c;
};
struct Head { char pad_0[4]; Tuple *first; };

// @ 0x10057f40 open 94% schedule: counts entry=1000 bi@5.0=0:0:0 fill and speed off match the scan and registers; the TLS index loads late and field_44 loads before field_4c
void __fastcall GdfCalcGenKillForAvail(tagBLOCK *block)
{
    BlockExt *b = (BlockExt *)block;
    void *a = b->field_44;
    void *c = b->field_48;
    void *d = b->field_4c;
    _ReadWriteBarrier(); // Fetch all three block fields before assigning TLS.
    tls_0.field_dd64 = a;
    tls_0.field_dd68 = c;
    tls_0.field_dd6c = d;
    GdfZeroGenKillForAvail();
    for (Tuple *t = ((Head *)block->field_1c)->first; t != block->first; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            GdfUpdateGenKillForAvail(t);
    }
    tls_0.field_dd64 = 0;
    tls_0.field_dd68 = 0;
    tls_0.field_dd6c = 0;
}
