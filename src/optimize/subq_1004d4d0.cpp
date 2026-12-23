// build: /GS
// @ 0x1004d4d0 open 75%
// OptIdentityCst: the constant c with x op c == x, or 0. OptIdentityCst(unsigned long,
// TupleType) from optimize.obj; the 2005 source (MSVC-2005-Decomp/c2/optimize.c:3926)
// has the same decision, the 2012 build hoists the class test and dispatches floats apart.
enum {
    OPADD = 0x52c,
    OPSUB = 0x52d,
    OPMUL = 0x52e,
    OPDIV = 0x52f,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x534,
    OPSHR = 0x537,
};

class TupleType {
public:
    unsigned bits;                  // bits 0..11 the size in bytes, 12..16 the base type
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned Size() const { return bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c
    char field_d[3];
    TupleType type;                 // +0x10
    char field_14[0x28 - 0x14];
    __int64 value;                  // +0x28
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeFloatConst(TupleType type, double value);
    static __int64 FixIval(__int64 value, TupleType type);
};

enum FPMOperation { FPM_OP_3 = 3 };
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);

extern double Flzero, Flone;

Tuple *__fastcall OptIdentityCst(unsigned long op, TupleType ty)
{
    if (((1u << ty.BaseType()) & 0x1e) != 0) {
        switch (op) {
        case OPADD: case OPSUB: case OPSHL: case OPOR: case OPXOR: case OPSHR:
            return Tuple::MakeIntConst(ty, 0);
        case OPMUL: case OPDIV:
            return Tuple::MakeIntConst(ty, 1);
        case OPAND:
            return Tuple::MakeIntConst(ty, Tuple::FixIval(~0LL, ty));
        }
        return 0;
    }
    if (ty.BaseType() != 5
        && !(ty.BaseType() == 0xc && ty.Size() <= 0x10)
        && !(ty.BaseType() == 0xd && ty.Size() <= 0x10))
        return 0;
    if (op == OPADD || op == OPSUB)
        return Tuple::MakeFloatConst(ty, Flzero);
    if (op == OPMUL) {
        if (!FPMOperationIsAllowed(FPM_OP_3))
            return 0;
        return Tuple::MakeFloatConst(ty, Flzero);
    }
    if (op == OPXOR)
        return Tuple::MakeFloatConst(ty, Flone);
    return 0;
}
