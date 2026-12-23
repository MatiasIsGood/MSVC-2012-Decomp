// Whether an instruction gives a value that is not 0: 1 for yes, 0 for no and -1 when that is unknown.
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
    static Tuple *FindProperDefSymBBLimited(Tuple *, tagSYM *, Tuple **, int);
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "accessors.h"
CHECKED_READ(def)
int BpIsNot0Result(Tuple *t);
// @ 0x10222db0 forced conv ?FindProperDefSymBBLimited@Tuple@@SIPAV1@PAV1@PAUtagSYM@@PAPAV1@H@Z dead=2,3
int BpIsNot0Result(Tuple *t)
{
    Tuple *last;
    while (t) {
        if (t->kind == 0xe)
            return 1;
        unsigned opcode = t->opcode;
        if (opcode && opcode < 0x4f5)
            return -1;
        Tuple *leaf;
        switch (opcode) {
        case 0x510:
            leaf = t->src;
            break;
        case 0x52c:
            return 1;
        case 0x532:
            leaf = t->src;
            if (BpIsNot0Result(In(leaf->kind, 6) && Read_def(leaf->sym) ? leaf->sym->def : Tuple::FindProperDefSymBBLimited(t, leaf->sym, &last, 10)))
                return 1;
            leaf = t->src->next;
            break;
        default:
            return 0;
        }
        if (1 << leaf->kind & 6 && Read_def(leaf->sym))
            t = leaf->sym->def;
        else
            t = Tuple::FindProperDefSymBBLimited(t, leaf->sym, &last, 10);
    }
    return 0;
}
