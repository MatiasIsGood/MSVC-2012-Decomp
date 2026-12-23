// @ 0x101ab280 open 21%
// Repeating a block-init bit pattern over the width of a type (cgintrin.obj).

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    unsigned type;                  // 0x10
    unsigned char field_14[4];      // 0x14
    Tuple *prev;                    // 0x18
    unsigned char field_1c[8];      // 0x1c
    union { int field_24; tagSYM *sym; };
    union {
        tagSYM *reg;
        struct { int ival_lo; int ival_hi; };
        __int64 ival;
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *Copy(Tuple *, int);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                             void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
};

extern TupleType g_103fa5dc, g_103fa5e8;
extern unsigned __int64 allshl(unsigned __int64, unsigned);
Tuple *__fastcall LoMakeTmpVarReg(TupleType);

Tuple *__fastcall CgiSetupRepeatedPatternForBlockInit(Tuple *a, TupleType type, Tuple *b)
{
    __int64 value;
    __int64 pattern;
    unsigned n;

    if (((a->type ^ type.bits) & 0xfff) == 0)
        return Tuple::Copy(a, 0);
    if (a->kind != 7) {
        Tuple *r = LoMakeTmpVarReg(type);
        return r;
    }
    value = a->ival;
    if (value == 0)
        return Tuple::MakeIntConst(type, 0);
    // The pattern of the type's width, repeated up to 64 bits.
    n = (a->type & 0xfff) * 8;
    pattern = value;
    for (unsigned i = n; i < 64; i++)
        pattern &= ~(1LL << i);
    __int64 repeated = pattern;
    for (unsigned i = n; i < 64; i += n)
        repeated |= pattern << i;
    return Tuple::MakeIntConst(type, repeated);
}
