// Stores the integers of a vector to separate places, one after the other.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    explicit TupleType(unsigned b) : bits(b) {}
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
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
extern const TupleType g_103fa87c;
// @ 0x102553f0 forced conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; frame align on; reg s395 edx
void VECT_CgMdStoreNoncontiguous_i32xN(Tuple *t, Tuple **places, Tuple *before, int count)
{
    TupleType type = t->type;
    TupleType element = places[0]->type;
    Tuple *size = Tuple::MakeIntConst(g_103fa87c, 4);
    for (int i = 0; i < count; i++) {
        if (i) {
            Tuple *vector = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, before);
            Tuple *shift = Tuple::MakeTmpUnary(0x50d, g_103fa87c, size, Tuple::InsertBefore, before);
            Tuple::MakeIntrinsic(0x2e6, type, t, vector->dst, shift->dst, Tuple::InsertBefore, before);
        }
        Tuple *vector = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, before);
        Tuple *value = Tuple::MakeTmpIntrinsic(0x2f7, element, vector->dst, Tuple::InsertBefore, before);
        Tuple::MakeUnary(0x510, element, places[i], value->dst, Tuple::InsertBefore, before);
    }
}
