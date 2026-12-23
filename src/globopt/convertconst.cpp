// build: /GS
// Converting a tuple's integer constant to the type of an instruction.
#include "real_constant.h"

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// Declared here, not in tuple.h: one more declaration there changes the code c2 makes for NColSubsumption (0x1009ab40).
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned operandFlags;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    static __int64 FixIval(__int64 value, TupleType type);
    static Tuple *MakeFloatConst(TupleType type, s_realt *r);
};

extern TupleType g_103e7930;
extern TupleType g_103e7920;

// An integer constant keeps its value where a register operand has its symbols.
static __forceinline __int64 &IntValue(Tuple *t) { return *(__int64 *)&t->field_28; }

// @ 0x10192ca0 open 93% frame: layout 0,1,2,3,10,4/5,6,7,8,9 leaves `sub esp, 0x14` for 0x18 (the cookie stays at -4, so it is not the padding) and ecx for eax in the copy of the type
Tuple *__fastcall GoptConvertConstant(TupleType type, Tuple *t)
{
    if ((1 << type.BaseType()) & 0x1e) {
        __int64 old = IntValue(t);
        IntValue(t) = Tuple::FixIval(IntValue(t), type);
        if (old == IntValue(t))
            t->type = type;
        else
            t->operandFlags |= 0x10000;
    } else {
        s_realt real;
        int low = t->field_28;
        if ((t->type.bits & 0x1f000) == 0x1000) {
            GoptConvertConstant(g_103e7930, t);
            real.value = low;
        } else {
            GoptConvertConstant(g_103e7920, t);
            real.value = (unsigned)low;
        }
        real.precision = 4;
        t = Tuple::MakeFloatConst(type, &real);
    }
    return t;
}
