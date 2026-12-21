#include "fleet/p2dpc_s016.h"

// @ 0x102316e0 forced frame align pad
void DPCCodeEmitter::GenOffset(Tuple *t, unsigned off)
{
    if (field_f0)
        text.Append("((");
    GenDwordOffset(t, off);
    if (field_f0)
        text.Append(") << 2 )");
}
