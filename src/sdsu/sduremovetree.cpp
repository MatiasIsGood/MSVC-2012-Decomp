// Unlinks and frees an expression tree together with the single definitions its operands come from.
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
    union { tagBLOCK *block; unsigned char operandFlags; };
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
    static void InsertListAfter(Tuple *, Tuple *);
    static void Free(Tuple *);
    static void Unlink(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
};
struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char flags;            // 0xb
    int field_c[3];
    Tuple *def;                     // 0x18
    int field_1c[2];
    unsigned long field_24;
};
static __forceinline bool HasDef(Tuple *leaf)
{
    return (1 << leaf->kind & 6) && leaf->sym->def;
}
// @ 0x1008d2d0 forced 0,1,2,3,4,12,11,7,8,9,10,6,13,14,15,16,17,21,18,5/19,20; counts entry=1000 fill; speed off; conv ?Free@Tuple@@SIXPAV1@@Z dead=0; frame align on
void SduRemoveTree(Tuple *t)
{
    if (!(1 << t->kind & 0xffe)) {
        for (Tuple *src = t->src; src; src = src->next)
            if (HasDef(src))
                SduRemoveTree(src->sym->def);
    } else if (HasDef(t))
        SduRemoveTree(t->sym->def);
    else if (t->kind == 6 && (!t->src || HasDef(t->src)) && (!t->dst || HasDef(t->dst)))
        SduRemoveTree(t->src->sym->def);
    Tuple::Unlink(t);
    Tuple::Free(t);
}
