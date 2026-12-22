#include "accessors.h"

CHECKED_READ(value)

CHECKED_READ(kind)

enum tagMEMPOOL { expressionPool = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[0x14];
    __int64 value;
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static __int64 FixIval(__int64, TupleType);
};
Tuple *FactGetFactor(Tuple *);

// @ 0x1016f0d0 open 86% regalloc: the original spills y and saves edi only on the two-constant path
int FactCmpConst(Tuple *a, Tuple *b)
{
    Tuple *x = FactGetFactor(a);
    Tuple *y = FactGetFactor(b);
    if (Read_kind(y) != 7)
        return Read_kind(x) == 7 ? -1 : 0;
    if (Read_kind(x) != 7)
        return 1;
    unsigned __int64 right = Read_value(y) < 0 ? -Read_value(y) : Read_value(y);
    unsigned __int64 left = Read_value(x) < 0 ? -Read_value(x) : Read_value(x);
    if (left > right)
        return -1;
    return left != right;
}

// @ 0x1004d580 open 93% regalloc: the original keeps y in ecx across the opcode dispatch and uses eax for the decrement chain
Tuple *FactGetCommonFactor(Tuple *a, Tuple *b, unsigned long opcode)
{
    Tuple *x = FactGetFactor(a);
    Tuple *y = FactGetFactor(b);
    if (Read_kind(x) == 7) {
        switch (opcode) {
        case 0x52e: {
            Tuple *factor = Tuple::Copy(y, expressionPool);
            if ((factor->type.bits & 0x1f000) == 0x1000) {
                factor->value = Tuple::FixIval(factor->value < 0 ? -factor->value : factor->value, factor->type);
            }
            return factor;
        }
        case 0x531: return Tuple::Copy(x, expressionPool);
        case 0x532: return Tuple::Copy(y, expressionPool);
        case 0x530:
        default:
            if (Read_kind(a) == 7)
                return Tuple::Copy(y, expressionPool);
            if (Read_kind(b) != 7 && y->value <= x->value)
                return Tuple::Copy(y, expressionPool);
            break;
        }
    }
    return Tuple::Copy(x, expressionPool);
}
