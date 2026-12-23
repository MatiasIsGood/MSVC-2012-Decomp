// Whether a memory operand may be replaced by the register it is copied from.
#include "tuple.h"

extern const long long Opcode_dope[];

// @ 0x10074bf0 open 68% other: opcode set of the decision tree transcribed from the compares; handler groups and return values guessed, profile block order and register homes differ
int __fastcall MscCanReplaceMemWithReg(Tuple *t, Tuple *u, tagSYM *sym, int flag)
{
    unsigned op = (unsigned)t->opcode;
    if (op == 0 || op >= 0x4f5)
        return 0;
    switch (op) {
    case 0x1e:
    case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28:
    case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f:
    case 0x30: case 0x31:
    case 0x64: case 0x65: case 0x69: case 0x6e: case 0x6f: case 0x7f:
    case 0xe6: case 0xea:
    case 0x10d: case 0x10e: case 0x118: case 0x11a: case 0x126: case 0x13e: case 0x144:
    case 0x146: case 0x147: case 0x149: case 0x14c: case 0x14d: case 0x14e: case 0x14f:
    case 0x150: case 0x15f:
    case 0x1b2: case 0x1c8: case 0x1d7: case 0x1d8: case 0x1d9: case 0x1da: case 0x1db:
    case 0x1dc:
    case 0x226: case 0x229: case 0x22e: case 0x230: case 0x247: case 0x249: case 0x24f:
    case 0x252: case 0x253: case 0x256: case 0x287: case 0x28e:
    case 0x2b1: case 0x2b3: case 0x2c2: case 0x2c3: case 0x2c5:
    case 0x335: case 0x338: case 0x33b: case 0x33f: case 0x343:
    case 0x374: case 0x377: case 0x379: case 0x380: case 0x384: case 0x3db:
    case 0x415: case 0x416: case 0x4c4: case 0x4c9: case 0x4cf: case 0x4d2:
    case 0x4e8: case 0x4ef:
        return 1;
    default:
        break;
    }
    if (op >= 0x10f && op <= 0x144) {
        if (!flag)
            return 0;
        if (Opcode_dope[op] & 0x40)
            return 1;
        return 1;
    }
    if (op >= 0x66 && op <= 0x67) {
        if (!flag)
            return 0;
        if (sym == 0)
            return 1;
        tagSYM *s = *(tagSYM **)((char *)sym + 0xc);
        if (*(unsigned *)((char *)s + 0x20) < 1)
            return 1;
        if (*(unsigned *)((char *)s + 0x20) <= 0x10)
            return 0;
        return 1;
    }
    return 1;
}
