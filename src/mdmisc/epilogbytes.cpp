// Predict the bytes saved when the epilogue adjusts a displacement.
#include "tuple.h"

struct DstInfo { char gap[0x20]; unsigned size; };

// Test the adjusted displacement first so both conditions stay in caller-saved registers.
// @ 0x101a0b20 open 100% regalloc: ecx holds 0xff instead of edx, and the two return paths are laid out differently.
int __fastcall MdmWillSaveEpilogBytes(Tuple *t, unsigned long delta)
{
    // Adding 0x80 unsigned maps the signed-byte range to [0, 255].
    unsigned v = t->src->field_38;
    unsigned adjusted = v - delta;
    int fitsDelta = adjusted + 0x80 <= 0xff;
    int fits = v + 0x80 <= 0xff;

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
