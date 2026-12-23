// Predict the bytes saved when the epilogue adjusts a displacement.
#include "tuple.h"

struct DstInfo { char gap[0x20]; unsigned size; };

// @ 0x101a0b20 forced 0,6,7,9,10,12,8,5,1,2,3,4,11
int __fastcall MdmWillSaveEpilogBytes(Tuple *t, unsigned long delta)
{
    int v = t->src->field_38;
    int adjusted = v - delta;
    int fits = v >= -0x80 && v <= 0x7f;
    int fitsDelta = adjusted >= -0x80 && adjusted <= 0x7f;

    if (t->opcode == 0x141 && ((DstInfo *)t->dst->field_28)->size < 0x98) {
        if (fitsDelta && !fits)
            return 3;
    } else {
        if (fitsDelta && !fits)
            return 4;
        if (fitsDelta == fits)
            return 1;
    }
    return 0;
}
