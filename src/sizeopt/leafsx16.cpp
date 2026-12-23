// Recognise a leaf that sign-extends the low 16 or the low 8 bits of its value.
// Init (0x1007da70) never reads its alignment argument.
enum TyBaseType { TySigned = 1 };
enum TyFEAlign { TyAlignDefault = 0 };

class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;                                  // bits 0..11 the size, 12..16 the base type
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};

struct Sym {
    char field_0[0x3a];
    unsigned char field_3a;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;                             // 0x0c
    char field_d[3];
    TupleType type;                                 // 0x10
    char field_14[0x24 - 0x14];
    Sym *sym;                                       // 0x24
    __int64 value;                                  // 0x28
    static __int64 FixIval(__int64 value, TupleType type);
};

// @ 0x10142ae0 forced 0,1,7,9,2,8,3,4,6,5; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
int SzoLeafHiSignExtensionOfLo8(Tuple *t)
{
    switch (t->kind) {
    case 1:
    case 2:
        return t->sym->field_3a & 1;
    case 7:
        {
            __int64 value = t->value;
            return (signed char)value == Tuple::FixIval(t->value, TupleType(TySigned, t->type.size(), TyAlignDefault));
        }
    }
    return 0;
}
