// Functions of fgopt.obj and inline.obj, from c2.dll 17.00.61030.
#include "tuple.h"

extern const long long Opcode_dope[];

// @ 0x10186020 open 93%
int __fastcall FgCheckConditionalInversion(Tuple *t, unsigned long *arg)
{
    if (t->kind == 0x1a)
        return 0;
    if (t->kind == 0xe || t->kind == 0x19 || t->kind == 0xf || t->kind == 0x18 || t->kind == 0x13)
        return 1;
    if (!(t->flags & 1))
        return 0;
    unsigned op = t->opcode;
    if (op == 0 || op >= 0x4f5)
        return 0;
    if (Opcode_dope[op] & 4) {
        if (t->kind != 0x11) {
            if (op == 0x21b || op == 2)
                return 2;
            switch (op) {
            case 0x26: *arg = 0x27; return 2;
            case 0x22:
            case 0x23: *arg = 0x23; return 2;
            case 0x24:
            case 0x25: *arg = 0x25; return 2;
            case 0x27: *arg = 0x26; return 2;
            case 0x28:
            case 0x29: *arg = 0x29; return 2;
            case 0x2a:
            case 0x2b: *arg = 0x2a; return 2;
            case 0x2c: *arg = 0x2d; return 2;
            case 0x2d: *arg = 0x2c; return 2;
            case 0x2e: *arg = 0x2f; return 2;
            case 0x2f: *arg = 0x2e; return 2;
            case 0x30:
            case 0x31: *arg = 0x31; return 2;
            case 0x8c: *arg = 0x8f; return 2;
            case 0x92: *arg = 0x93; return 2;
            case 0x91: *arg = 0x8e; return 2;
            case 0x8f: *arg = 0x8c; return 2;
            case 0x8e: *arg = 0x91; return 2;
            case 0x8d: *arg = 0x90; return 2;
            case 0x93: *arg = 0x92; return 2;
            case 0x90: *arg = 0x8d; return 2;
            case 0x277: *arg = 0x276; return 2;
            case 0x276: *arg = 0x277; return 2;
            case 0x12a: *arg = 0x12b; return 2;
            case 0x279: *arg = 0x278; return 2;
            case 0x282: *arg = 0x283; return 2;
            case 0x283: *arg = 0x282; return 2;
            case 0x284: *arg = 0x285; return 2;
            case 0x285: *arg = 0x284; return 2;
            case 0x27a: *arg = 0x27b; return 2;
            case 0x27c: *arg = 0x27d; return 2;
            case 0x27d: *arg = 0x27c; return 2;
            case 0x27e: *arg = 0x27f; return 2;
            case 0x27f: *arg = 0x27e; return 2;
            case 0x280: *arg = 0x281; return 2;
            case 0x281: *arg = 0x280; return 2;
            case 0x27b: *arg = 0x27a; return 2;
            case 0x278: *arg = 0x279; return 2;
            case 0x12b: *arg = 0x12a; return 2;
            }
            return 0;
        }
        if (t->field_3c == 0) {
            if (op == 0x54d)
                return 3;
            if (op <= 0x5bb)
                return 1;
            if (op >= 0x71d)
                return 1;
            if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
                return 1;
        }
        return 3;
    }
    if (Opcode_dope[op] & 2)
        return 1;
    return 0;
}
