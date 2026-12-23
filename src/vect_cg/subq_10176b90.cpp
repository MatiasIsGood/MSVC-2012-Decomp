// build: ltcg
// Scalar reduction code generation for a vectorised reduction (vect_cg.obj).
struct tagSYM;
struct s_realt;

enum ISA_AVAILABILITY { ISA_NONE = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class VectorOpcodeTable {
public:
    unsigned short match(unsigned long, TupleType, int, ISA_AVAILABILITY) const;
};
extern VectorOpcodeTable g_10304000;
extern int Flzero;

struct tagSYM {
    char field_0[0x20];
    int field_20;
};

class Tuple;

// The record a reduction tuple points at (Tuple +0x3c), read at +0xc/+0x1c/+0x28/+0x5c.
struct tagReduction {
    char field_0[0xc];
    tagReduction *field_c;
    char field_10[0xc];
    tagReduction *field_1c;
    char field_20[8];
    int field_28;
    char field_2c[0x30];
    Tuple *field_5c;
};

class Tuple;
typedef void (*Insert)(Tuple *, Tuple *);
class Tuple {
public:
    int field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    char field_d[3];
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    int line;
    tagSYM *sym;                    // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    int field_3c;                   // 0x3c
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeFloatConst(TupleType, s_realt *);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceAndUnlinkDst(Tuple *, Tuple *, Tuple *);
    static void Remove(Tuple *, int);
};

unsigned char __fastcall sub_10176e50(Tuple *, Tuple *);
TupleType VECT_CgVectorizeType(TupleType, int, TupleType *);
Tuple *VECT_UnrollReduction(Tuple *, Tuple *, Tuple *, int);
void VECT_CgReductionVectorToScalar(Tuple *, Tuple *, Tuple *, Tuple *, int, ISA_AVAILABILITY);

// @ 0x10176b90 open 91% regalloc: one extra local slot, different register picks (ebx/esi/edi roles), match call passes this differently; profile layout
void __fastcall VECT_GenerateScalarReductionCode(Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e,
                                                int width, ISA_AVAILABILITY isa)
{
    unsigned char flag = sub_10176e50(d, e);
    TupleType type = c->type;
    TupleType vecType = VECT_CgVectorizeType(type, width, 0);
    Tuple *tmp = Tuple::MakeTmpVar(vecType);
    unsigned short op = g_10304000.match(0x56c, type, width, isa);
    Tuple *intrinsic = Tuple::MakeIntrinsic(op, vecType, tmp, a, Tuple::InsertBefore, 0);
    Tuple *copy = Tuple::MakeTmpUnary(0x50d, type, c->dst, Tuple::InsertBefore, intrinsic);
    Tuple::AppendSrc(intrinsic, copy->dst);
    Tuple *zero;
    if ((type.bits & 0x1f000) == 0x5000)
        zero = Tuple::MakeFloatConst(type, (s_realt *)&Flzero);
    else
        zero = Tuple::MakeIntConst(type, 0);
    int count = (vecType.bits & 0xfff) / (type.bits & 0xfff);
    for (int i = 1; i < count; i++) {
        Tuple *part = Tuple::MakeTmpUnary(0x50d, type, zero, Tuple::InsertBefore, intrinsic);
        Tuple::AppendSrc(intrinsic, part->dst);
    }
    Tuple *last = 0;
    for (Tuple *p = e->src; p != 0; p = p->next) {
        if (p->kind == 2 && p->sym->field_20 == c->dst->sym->field_20) {
            last = p;
            break;
        }
    }
    Tuple::ReplaceAndUnlinkSrc(e, last, tmp);
    Tuple::ReplaceAndUnlinkDst(e, e->dst, tmp);
    if (flag) {
        Tuple *unrolled = VECT_UnrollReduction(c, e, intrinsic, width);
        VECT_CgReductionVectorToScalar(d, ((tagReduction *)a->field_3c)->field_5c, tmp, unrolled,
                                       width, isa);
        if (flag) {
            ((tagReduction *)a->field_3c)->field_1c->field_28 <<= 1;
            ((tagReduction *)a->field_3c)->field_c->field_28 <<= 1;
        }
    }
    Tuple::Remove(b, 0);
}
