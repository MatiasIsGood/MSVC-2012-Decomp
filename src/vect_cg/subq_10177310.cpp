// @ 0x10177310 open 89% regalloc: the source shape matches (source check, MakeTmpVar, VECT_CgVectorizeType, match, MakeIntConst/MakeFloatConst, MakeTmpUnary, MakeIntrinsic, VECT_WidenConverts_FeedLd, Copy, ReplaceAndUnlinkSrc/Dst, InsertAfter); the original keeps isa in ecx and pushes a dead 0x56b before match, ours loads vectorOpcodeTable into ecx, and the frame/loop head differ
// vect_cg.obj: VECT_UnrollReduction. Turn an unrolled reduction into its vector
// form: check the reduction source tuple, make the vector type and the intrinsic,
// copy the tuple and redirect its sources and destination.

enum ISA_AVAILABILITY { ISA_NONE = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct s_realt {
    unsigned long v[2];
};

class Tuple;
struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // 0x18
};

typedef void (*Insert)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d;
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    tagSYM *sym;                    // 0x24
    tagSYM *reg;                    // 0x28
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *Copy(Tuple *, int);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceAndUnlinkDst(Tuple *, Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
};
extern "C" Tuple *__fastcall MakeFloatConst(TupleType, void *);
extern s_realt Flzero;

class VectorOpcodeTable {
public:
    unsigned short match(unsigned long, TupleType, int, ISA_AVAILABILITY) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;

TupleType VECT_CgVectorizeType(TupleType, int, TupleType *);

struct Pair {
    Tuple *first;
    Tuple *second;
};
Pair VECT_WidenConverts_FeedLd(Tuple *, int);

Tuple *__fastcall VECT_UnrollReduction(Tuple *a, Tuple *b, Tuple *c, Tuple *d, int n,
                                       ISA_AVAILABILITY isa)
{
    Tuple *src = d->src;
    Tuple *next = src->next;
    if (!((1 << next->kind) & 6))
        return 0;
    if (next->sym->def == 0)
        return 0;
    Tuple *def = next->sym->def;
    if (def->opcode != 0x512)
        return 0;
    Tuple *tmpVar = Tuple::MakeTmpVar(c->type);
    TupleType scalar, vector;
    vector = VECT_CgVectorizeType(b->type, n, &scalar);
    unsigned short op = vectorOpcodeTable.match(0x56b, b->type, n, isa);
    Tuple *konst;
    if ((b->type.bits & 0x1f000) == 0x5000) {
        konst = MakeFloatConst(b->type, &Flzero);
        konst->type = scalar;
    } else {
        konst = Tuple::MakeIntConst(b->type, 0);
    }
    Tuple *tmp = Tuple::MakeTmpUnary(0x50d, b->type, konst, Tuple::InsertAfter, c);
    Tuple *intrin = Tuple::MakeIntrinsic(op, vector, tmpVar, tmp->dst, Tuple::InsertAfter, tmp);
    Pair p = VECT_WidenConverts_FeedLd(def, n);
    Tuple *copy = Tuple::Copy(d, 0);
    Tuple::ReplaceAndUnlinkSrc(copy, copy->src->next, p.second);
    Tuple::ReplaceAndUnlinkSrc(copy, copy->src, tmpVar);
    Tuple::ReplaceAndUnlinkDst(copy, copy->dst, tmpVar);
    Tuple::InsertAfter(d, copy);
    return copy;
}
