// Replaces the formal parameters in a list of instructions, and in the lists that these hold.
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
    static void ClearLinenumbers(Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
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
static __forceinline int Among(signed char kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "accessors.h"
CHECKED_READ(def)
CHECKED_READ(next)

struct tagFUNCBODY { char field_0[0x1c]; Tuple *list; };
struct tagFUNC { char field_0[8]; tagFUNCBODY **body; };
struct tagFUNCSYM { char field_0[0x34]; tagFUNC *func; };
struct tagSCOPEITEM { int field_0; tagFUNCSYM *sym; };
void RewriteFormal(Tuple *t, Tuple *leaf, Tuple *(*replace)(Tuple *, Tuple *, Tuple *));
// @ 0x100b99e0 forced 0,1,17,18,2,3,5,7,8,11,12,13,16~,9,10,14,15,4/6; frame align pad
void RewriteFormals(Tuple *t)
{
    do {
        if (!(t->flags & 1))
            continue;
        if (t->opcode == 0x555)
            RewriteFormals((Tuple *)t->field_3c);
        else if (t->opcode == 0x579) {
            RewriteFormals((*((tagSCOPEITEM *)t->field_3c)->sym->func->body)->list);
            Tuple::ClearLinenumbers((*((tagSCOPEITEM *)t->field_3c)->sym->func->body)->list, 0);
        } else if (t->opcode == 0x58d)
            RewriteFormals((Tuple *)t->field_3c);
        Tuple *next;
        for (Tuple *leaf = t->src; leaf; leaf = next) {
            next = leaf->next;
            if (In(leaf->kind, 0xc) && leaf->sym->kind == 5)
                RewriteFormal(t, leaf, Tuple::ReplaceSrc);
        }
        for (Tuple *leaf = t->dst; leaf; leaf = next) {
            next = leaf->next;
            if (1 << leaf->kind & 0xc && leaf->sym->kind == 5)
                RewriteFormal(t, leaf, Tuple::ReplaceDst);
        }
    } while ((t = t->next) != 0);
}
