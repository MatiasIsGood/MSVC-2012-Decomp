// Lowering: build the high half of a multiply.
#include "fleet/lower_main.h"

struct MulHiSym { char pad[0x20]; int field_20; };
struct LowerState {                             // the thread's state from offset 8 on
    char field_0[0x113ec];
    char *physRegs;                             // 0x64 bytes for each register
};
extern __declspec(thread) LowerState tls_8;
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int bits, int offset);

static __forceinline TupleType TypeOfBits(unsigned bits)
{
    TupleType type;
    type.bits = bits;
    return type;
}

static __forceinline char *PhysRegs()
{
    LowerState *state = &tls_8;
    __assume(state != 0);                       // keeps the address in a register of its own
    return state->physRegs;
}

static __forceinline int SizeOfBits(unsigned bits)
{
    int size = bits & 0xfff;
    __assume(size != 0);                        // keeps the masked size in a register of its own
    return size;
}

// @ 0x101a9c30 forced reg _state$1 ecx
Tuple * __fastcall LoMulHi(Tuple *t)
{
    unsigned bits = t->type.bits;
    unsigned long op = 0x163;
    if ((bits & 0x1f000) != 0x2000)
        op -= 0x6f;
    t->opcode = MapOpcode(op);
    Tuple *oldDst = t->dst;
    Tuple *reg = Tuple::MakePhysReg(
        ((MulHiSym *)RegGetSubReg((tagSYM *)(PhysRegs() + 0x64), SizeOfBits(bits) * 8, 0))->field_20, TypeOfBits(bits));
    *(int *)&reg->block |= 0x40;
    reg->next = oldDst;
    t->dst = reg;
    return t;
}
