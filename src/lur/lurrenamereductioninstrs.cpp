// Gives the copies of a reduction their own temporary and returns it.
enum tagMEMPOOL { POOL_NONE };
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
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
};
struct tagBLOCK;
struct tagLOOP;
struct tagSYMLINK { char field_0[0x10]; int field_10; };
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    unsigned char bits9;
    unsigned char bitsA;
    unsigned char field_b;
    tagSYMLINK *owner;
    char field_10[8];
    Tuple *def;
    char field_1c[4];
    int number;
    char field_24[0x16];
    unsigned short flags;
    char field_3c[8];
    unsigned char bits44;
};
struct tagTUPLIST { Tuple *instr; char field_4[0x10]; tagTUPLIST *next; };
struct LURINFO {
    char field_0[0x10];
    int peeled;
    int unrolled;
    char field_18[0x20];
    Tuple *first;
    int field_3c;
    Tuple *limit;
    Tuple *step;
    Tuple *induction;
    Tuple *increment;
    char field_50[0xc];
    tagTUPLIST *modified;
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;
    Tuple *last;
    char field_24[0x88];
    tagLOOP *loop;
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *inner;
    tagLOOP *outer;
    char field_c[8];
    tagBLOCK *head;
    tagBLOCK *tail;
    char field_1c[0x24];
    LURINFO *lur;
    tagTUPLIST *ivs;
    char field_48[4];
    int flags;
};

int LurSymsEqual(tagSYM *, tagSYM *);
void SymPromoteTmpvar(tagSYM *, int);
// @ 0x101ac190 forced 0,1,2,3,6,7,8,11,12,13,14,4,5,9,10; frame align pad
Tuple *LurRenameReductionInstrs(Tuple *list, Tuple *reduction)
{
    Tuple *dst = reduction->dst;
    tagSYM *sym = dst->sym;
    Tuple *tmp = Tuple::MakeTmpVar(dst->type);
    SymPromoteTmpvar(tmp->sym, 1);
    for (Tuple *t = list; t; t = t->next)
        if (t->flags & 1) {
            Tuple *next;
            for (Tuple *leaf = t->src; leaf; leaf = next) {
                next = leaf->next;
                if (leaf->kind == 2 && LurSymsEqual(leaf->sym, sym))
                    Tuple::ReplaceSrc(t, leaf, Tuple::Copy(tmp, POOL_NONE));
            }
            for (Tuple *leaf = t->dst; leaf; leaf = next) {
                next = leaf->next;
                if (leaf->kind == 2 && LurSymsEqual(leaf->sym, sym))
                    Tuple::ReplaceDst(t, leaf, Tuple::Copy(tmp, POOL_NONE));
            }
        }
    return tmp;
}
