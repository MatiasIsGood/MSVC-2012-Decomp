// VECT_UnrollReduction (vect_cg.obj).
#include <utility>

enum ISA_AVAILABILITY { ISA_NONE = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM;
class Tuple {
public:
    void *field_0;                  // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    int line;                       // 0x20
    union { tagSYM *sym; unsigned char size; };              // 0x24
    union { int field_28; tagSYM *reg; };                    // 0x28
    union { int field_2c; tagSYM *indirect; };               // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeFloatConst(TupleType, struct s_realt *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *,
                               void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *,
                                void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *Copy(Tuple *, int);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceAndUnlinkDst(Tuple *, Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
};
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;              // 0x18
};
struct s_realt {
    double value;
    short field_8;
    short precision;
};
extern s_realt Flzero;
class VectorOpcodeTable {
public:
    unsigned short match(unsigned long key, TupleType type, int x, ISA_AVAILABILITY isa) const;
};
extern VectorOpcodeTable g_10304000;
void VECT_CgVectorizeType(TupleType *vector, int width, TupleType *element, TupleType type);
std::pair<Tuple *, Tuple *> VECT_WidenConverts_FeedLd(Tuple *, int);

#define IS_SYM_LEAF(t) ((1 << (t)->kind) & 6)
#define DEFINITION(t) ((t)->sym->definition)

// @ 0x10177310 open
Tuple *__fastcall VECT_UnrollReduction(Tuple *t, Tuple *other, Tuple *where, Tuple *x, int width,                                       ISA_AVAILABILITY isa)
{
    Tuple *p = x->src->next;
    if (!p || !IS_SYM_LEAF(p) || !DEFINITION(p))
        return 0;
    Tuple *def = DEFINITION(p);
    if (def->opcode == 0x512) {
        Tuple *tmp = Tuple::MakeTmpVar(where->type);
        TupleType element, vector;
        VECT_CgVectorizeType(&vector, width, &element, other->type);
        unsigned short op = g_10304000.match(0x56b, other->type, width, isa);
        Tuple *zero = (vector.bits & 0x1f000) == 0x5000
                          ? Tuple::MakeFloatConst(other->type, &Flzero)
                          : Tuple::MakeIntConst(other->type, 0);
        Tuple *unary = Tuple::MakeTmpUnary(0x50d, other->type, zero, Tuple::InsertAfter, where);
        Tuple *intrinsic = Tuple::MakeIntrinsic(op, vector, unary->dst, Tuple::InsertAfter, unary);
        std::pair<Tuple *, Tuple *> pair = VECT_WidenConverts_FeedLd(def, width);
        Tuple *copy = Tuple::Copy(x, 0);
        Tuple::ReplaceAndUnlinkSrc(copy, copy->src->next, pair.second);
        Tuple::ReplaceAndUnlinkSrc(copy, copy->src, tmp);
        Tuple::ReplaceAndUnlinkDst(copy, copy->dst, tmp);
        Tuple::InsertAfter(x, copy);
        return copy;
    }
    return 0;
}
