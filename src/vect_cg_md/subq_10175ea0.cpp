// @ 0x10175ea0 open 78%
// VECT_CgMdTranslateReduce_i128 (vect_cg_md.obj): translates a 128-bit vector reduction:
// builds the intermediate unary/intrinsic tuples for the reduction width and returns the
// last one. Reconstructed from the 2012 listing only (no 2005/2008 source exists).
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void Unlink(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void ChangeSDSUtoSDMU(Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeSymSimple(tagSYM *);
};
struct tagSYM {
    char pad_0[0x18];
    Tuple *def;                 // 0x18
};
enum ISA_AVAILABILITY { ISA_NONE };
class VectorOpcodeTable {
public:
    unsigned short match(unsigned long opcode, TupleType type, int width, ISA_AVAILABILITY isa) const;
};
extern VectorOpcodeTable g_10304000;
extern TupleType g_103fa87c;
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

Tuple *__fastcall VECT_CgMdTranslateReduce_i128(Tuple *a, TupleType t1, Tuple *before)
{
    TupleType type = a->type;
    int width = 8;
    Tuple *first, *second, *third;

    first = Tuple::MakeTmpUnary(0x50d, type, a, Tuple::InsertBefore, before);
    second = Tuple::MakeTmpUnary(0x50d, g_103fa87c, Tuple::MakeIntConst(g_103fa87c, width),
                                 Tuple::InsertBefore, before);
    third = Tuple::MakeTmpIntrinsic(0x2e6, type, second->dst, Tuple::InsertBefore, first->dst);
    if (((1u << a->kind) & 6) && a->sym->def != 0)
        Tuple::ChangeSDSUtoSDMU(a->sym->def);
    first = Tuple::MakeTmpUnary(0x50d, type, first, Tuple::InsertBefore, before);
    second = Tuple::MakeTmpUnary(0x50d, type, third->dst, Tuple::InsertBefore, before);
    unsigned short number = g_10304000.match(0x52c, t1, 0x80, ISA_NONE);
    third = Tuple::MakeTmpIntrinsic(number, type, second->dst, Tuple::InsertBefore, first->dst);
    int half = width / 2;
    if (half < (int)(t1.bits & 0xfff)) {
        if ((t1.bits & 0xfff) == 4) {
            first = Tuple::MakeTmpUnary(0x50d, type, third->dst, Tuple::InsertBefore, before);
            return Tuple::MakeTmpIntrinsic(0x2f7, t1, first->dst, Tuple::InsertBefore, before);
        }
        if ((t1.bits & 0xfff) == 8) {
            first = Tuple::MakeTmpUnary(0x50d, type, third->dst, Tuple::InsertBefore, before);
            return Tuple::MakeTmpIntrinsic(0x75b, t1, first->dst, Tuple::InsertBefore, before);
        }
    }
    {
        tagSYM *eq = SymMakeEquiv(a->sym, t1, 0, 0);
        Tuple *simple = Tuple::MakeSymSimple(eq);
        Tuple *u = Tuple::MakeTmpUnary(0x510, t1, simple, Tuple::InsertBefore, before);
        Tuple::ChangeSDSUtoSDMU(a->sym->def);
        return u;
    }
}
