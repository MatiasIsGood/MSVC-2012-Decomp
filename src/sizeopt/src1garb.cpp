// Whether an instruction leaves garbage in the high half of its first source: a conversion to a smaller type
// leaves (8 - the size) * 8 bits, an instruction of opcode 0x531 with a constant for its second source adds
// them to the constant's own high zeros, and one of opcode 0x537 with a register or constant destination leaves
// the difference between the destination's byte at +0x39 and the constant.
#include "fleet/tuple_s012.h"

extern int __fastcall SzoLeafHiZero(Tuple *);

struct tagSYM {
    char pad_0[0x18];
    void *field_18;                                // 0x18: the instruction that defines the symbol
    char pad_1c[0x28 - 0x1c];
    int field_28;                                  // 0x28, 0x2c: a 64-bit value
    int field_2c;
    char pad_30[0x39 - 0x30];
    unsigned char field_39;                        // what it counts is not known
};

enum { OPCODE_CONVERT = 0x514, OPCODE_0x531 = 0x531, OPCODE_0x537 = 0x537, KIND_CONST_INT = 7 };

// The bit of the tuple's kind in 6 (the register and constant kinds), as a mask that is tested.
static __forceinline unsigned regKindMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10142ff0 open 86% regalloc: with `prio _t$1 first; prio _low$1 2; reg _t$1 edx; reg _low$1 edi; reg _src$1 ebx;
// reg _dst$1 esi; reg _opcode$1 ecx` the prologue and the opcode 0x537 case are the original's up to the definition's
// test. Left: this build then keeps the second source in ebx in place of the first, where the original reloads it
// from `[ebx + 4]` (no `copyprop` site changes that), and compares the 64-bit value and the byte at +0x39 through
// that register where the original loads them again for the return. The conversion's block and its cold piece are
// placed in line; the block order was not searched.
int __fastcall SzoInstrSrc1HiGarb(Tuple *t)
{
    unsigned short low = (unsigned short)t->type.bits;
    if ((low & 0xfff) > 8)
        return 0;
    unsigned opcode = t->opcode;
    if (opcode == OPCODE_CONVERT && (low & 0xfff) < ((unsigned short)t->src->type.bits & 0xfff))
        return (8 - (low & 0xfff)) * 8;
    Tuple *src = t->src;
    if (!src || !src->next)
        return 0;
    if (src->next->kind != KIND_CONST_INT)
        return 0;
    switch (opcode) {
    case OPCODE_0x531:
        return SzoLeafHiZero(src->next) + (8 - (low & 0xfff)) * 8;
    case OPCODE_0x537: {
        Tuple *dst = t->dst;
        if (regKindMask(dst) && ((tagSYM *)dst->field_24)->field_18 && *(long long *)&src->next->field_28 >= 0 &&
            ((tagSYM *)dst->field_24)->field_39 > src->next->field_28)
            return ((tagSYM *)dst->field_24)->field_39 - src->next->field_28;
        break;
    }
    }
    return 0;
}
