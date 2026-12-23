// Loading a 64-bit immediate from a register that already holds a value near it (mdmisc.obj): a copy, or `lea` with a
// byte of displacement.
struct tagSYM {
    unsigned char field_0[0x24];
    unsigned size;                  // 0x24: in bits
};

class TupleType {
public:
    unsigned bits;                  // bits 0 to 11: the size in bytes
    TupleType() : bits(0) {}
    // TupleType arguments are copy-constructed into their stack slots.
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char field_c[4];
    TupleType type;                 // 0x10
    unsigned char field_14[0x28 - 0x14];
    __int64 ival;                   // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *MakeReg(unsigned long opcode, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index);
    static Tuple *PrependSrc(Tuple *t, Tuple *src);
};

unsigned long MapOpcode(unsigned long opcode);
tagSYM *RegGetSubReg(tagSYM *reg, unsigned long bits, unsigned long offset);
Tuple *SzoRetypeLeaf(Tuple *leaf, TupleType type, int flag);

extern TupleType g_103fa808;        // the type of an address
extern TupleType g_103fa80c;        // the type of a 4-byte integer

// @ 0x10141920 open 85%
int MdmShortenLoadImmedWithReg(Tuple *t, Tuple *known, tagSYM *reg)
{
    __int64 value = t->src->ival;
    __int64 delta = value - known->ival;
    if ((unsigned __int64)(delta + 0x80) > 0xff)
        return 0;
    Tuple::UnlinkSrc(t, t->src);
    if (delta) {
        if (reg->size != 0x40)
            reg = RegGetSubReg(reg, 0x40, 0);
        t->opcode = MapOpcode(0x114);
        Tuple::PrependSrc(t, Tuple::MakeEa(0x4fe, g_103fa808, 0, (long)delta,
                                           Tuple::MakeReg(0x4fb, g_103fa808, reg, reg), 0));
    } else {
        unsigned bits = (*(unsigned short *)&t->type.bits & 0xfff) * 8;
        if (reg->size != bits)
            reg = RegGetSubReg(reg, bits, 0);
        t->opcode = MapOpcode(0x13b);
        Tuple::PrependSrc(t, Tuple::MakeReg(0x4fb, t->type, reg, reg));
    }
    // A value that is not negative needs only the low half of the register.
    if (value >= 0 && (*(unsigned short *)&t->type.bits & 0xfff) == 8) {
        SzoRetypeLeaf(t->dst, g_103fa80c, 0);
        if (t->opcode == 0x13b)
            SzoRetypeLeaf(t->src, g_103fa80c, 0);
        t->type.bits = g_103fa80c.bits;
    }
    return 1;
}
