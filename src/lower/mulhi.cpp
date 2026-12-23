// Lowering: build the high half of a multiply.
#include "tuple.h"

// A machine register.
struct tagSYM {
    char field_0[0x20];
    unsigned long number;               // 0x20
    char field_24[0x64 - 0x24];
};

// The thread's state, reached through a pointer to its offset 8.
struct LowerState {
    char field_8[0x113f4 - 8];
    tagSYM *registers;                  // 0x113f4
};
extern __declspec(thread) LowerState tls_8;

static __forceinline LowerState *GetState()
{
    LowerState *state = &tls_8;
    __assume(state != 0);               // keeps the pointer apart from the member's offset (docs/codegen.md)
    return state;
}

unsigned long MapOpcode(unsigned long opcode);
tagSYM *RegGetSubReg(tagSYM *reg, int bits, int offset);

static __forceinline int SizeInBits(unsigned bits)
{
    unsigned size = bits & 0xfff;
    return size * 8;
}

static __forceinline TupleType FromBits(unsigned bits)
{
    TupleType type;
    type.bits = bits;
    return type;
}

// @ 0x101a9c30 forced reg _bits$1 ebx; reg _t$1 edi
Tuple *LoMulHi(Tuple *t)
{
    unsigned bits = t->type.bits;
    unsigned long opcode = 0x163;
    if (((bits >> 12) & 0x1f) != 2)
        opcode = 0xf4;
    t->opcode = MapOpcode(opcode);
    Tuple *dst = t->dst;
    // The product's high half is in the second register.
    Tuple *reg = Tuple::MakePhysReg(RegGetSubReg(&GetState()->registers[1], SizeInBits(bits), 0)->number, FromBits(bits));
    reg->operandFlags |= 0x40;
    reg->next = dst;
    t->dst = reg;
    return t;
}
