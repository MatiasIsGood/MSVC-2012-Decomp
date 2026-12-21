#include "fleet/pogo_s021.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// Record where a multi-probe's assignments were placed.
// @ 0x10205830 exact
void __fastcall PogoPlaceMultiProbeAssignments(tagLOOP *loop, Tuple *a, Tuple *b, Tuple *c)
{
    Tuple *chosen;
    if (a == b) {
        if (((PogoProbeData *)c->field_28)->field_4 == 0xe)
            chosen = a;
        else
            chosen = c;
    } else {
        chosen = b;
    }
    ((PogoProbeData *)c->field_28)->field_1c = chosen;
    void *value = ((PogoProbeData *)b->field_28)->field_28;
    _ReadWriteBarrier(); // Finish the source load before reloading the destination.
    ((PogoProbeData *)c->field_28)->field_20 = value;
}
