// Deciding whether the flag reader after a compare can be inverted, and to which opcode.
// build: /Oy
#include "tuple.h"

extern const long long Opcode_dope[];

// @ 0x10186020 open 94% regalloc: the dense setcc jump tables' opcode-to-body assignment cannot be read from the binary (bodies kept from the observed set); t lands in ebp against the original's edi, an extra push ecx slot, and the second Opcode_dope load is CSEd into edi
int __fastcall FgCheckConditionalInversion(Tuple *t, unsigned long *newOp)
{
    unsigned op;

    if (t->kind == KIND_LABEL)
        return 0;
    if (t->kind == 0xe || t->kind == 0x19 || t->kind == 0xf || t->kind == 0x18 || t->kind == 0x13)
        return 1;
    if (!(t->flags & TUPLE_IS_INSTR))
        return 0;
    op = (unsigned)t->opcode;
    if (op == 0 || op >= 0x4f5)
        return 0;
    if ((Opcode_dope[op] & 4) == 0)
        return (Opcode_dope[op] & 2) != 0;
    if (t->kind == 0x11) {
        if (t->condSetterList != 0)
            return 3;
        if (op == 0x54d)
            return 3;
        if (op <= 0x5bb)
            return 1;
        if (op >= 0x71d)
            return 1;
        if (op == 0x627)
            return 1;
        if (op == 0x63f)
            return 1;
        if (op == 0x6ae)
            return 1;
        if (op == 0x6af)
            return 1;
        return 3;
    }
    if (op == 0x21b || op == 2)
        return 2;
    switch (op) {
    case 0x22: *newOp = 0x23; return 2;
    case 0x23: *newOp = 0x23; return 2;
    case 0x24: *newOp = 0x2d; return 2;
    case 0x25: *newOp = 0x26; return 2;
    case 0x26: *newOp = 0x2c; return 2;
    case 0x27: *newOp = 0x29; return 2;
    case 0x28: *newOp = 0x2a; return 2;
    case 0x29: *newOp = 0x27; return 2;
    case 0x2a: *newOp = 0x27; return 2;
    case 0x2b: *newOp = 0x25; return 2;
    case 0x2c: *newOp = 0x26; return 2;
    case 0x2d: *newOp = 0x2d; return 2;
    case 0x2e: *newOp = 0x2e; return 2;
    case 0x2f: *newOp = 0x2f; return 2;
    case 0x30: *newOp = 0x2f; return 2;
    case 0x31: *newOp = 0x31; return 2;
    case 0x8c: *newOp = 0x8f; return 2;
    case 0x8d: *newOp = 0x91; return 2;
    case 0x8e: *newOp = 0x8c; return 2;
    case 0x8f: *newOp = 0x8e; return 2;
    case 0x90: *newOp = 0x8d; return 2;
    case 0x91: *newOp = 0x93; return 2;
    case 0x92: *newOp = 0x92; return 2;
    case 0x93: *newOp = 0x90; return 2;
    case 0x12a: *newOp = 0x12b; return 2;
    case 0x12b: *newOp = 0x8c; return 2;
    case 0x276: *newOp = 0x277; return 2;
    case 0x277: *newOp = 0x276; return 2;
    case 0x278: *newOp = 0x8d; return 2;
    case 0x279: *newOp = 0x278; return 2;
    case 0x27a: *newOp = 0x285; return 2;
    case 0x27b: *newOp = 0x284; return 2;
    case 0x27c: *newOp = 0x281; return 2;
    case 0x27d: *newOp = 0x283; return 2;
    case 0x27e: *newOp = 0x282; return 2;
    case 0x27f: *newOp = 0x280; return 2;
    case 0x280: *newOp = 0x27f; return 2;
    case 0x281: *newOp = 0x27c; return 2;
    case 0x282: *newOp = 0x27e; return 2;
    case 0x283: *newOp = 0x27d; return 2;
    case 0x284: *newOp = 0x27b; return 2;
    case 0x285: *newOp = 0x285; return 2;
    }
    return 0;
}
