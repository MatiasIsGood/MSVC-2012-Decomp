// Converting a tuple's source to a wanted type (vectoriser).
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    unsigned short type;                            // low half of the 4-byte TupleType at +0x10
    unsigned short field_12;
    int field_14;
    Tuple *prev;
    void *field_1c;
    int field_20;
    int field_24, field_28, field_2c;
    Tuple *src;
    Tuple *dst;
    static Tuple *__fastcall ChangeLeafType(Tuple *, TupleType);
    static Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
};

// @ 0x10164450 forced 0,4,1,2,3
Tuple *__fastcall VNF_ConvertSrc(Tuple *t, TupleType type, Tuple *b)
{
    if (!TupleType::EquivType(*(TupleType *)&t->type, type)) {
        if (((t->type ^ (unsigned short)type.bits) & 0xfff) == 0)
            t = Tuple::ChangeLeafType(t, type);
        else
            t = Tuple::MakeTmpUnary(0x514, type, t, Tuple::InsertBefore, b)->dst;
    }
    return t;
}
