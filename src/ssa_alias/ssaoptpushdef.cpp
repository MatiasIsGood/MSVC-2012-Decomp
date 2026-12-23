// Gives a leaf its definition number and notes the value it holds.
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
    unsigned ssaKind : 2;
    unsigned defNo : 30;
    Tuple *prev;
    union { tagBLOCK *block; unsigned leafFlags; };
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; struct { unsigned char size; unsigned char state; }; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    void set_ssa_DefNo(unsigned);
};
enum SSA_CONTEXT { SSA_NONE, SSA_ONE, SSA_TWO };
void SsaRealloc(int, int);
struct TLSBLOCK { char field_0[0x11488]; int *values; char field_1148c[0x1c]; unsigned capacity; char field_114ac[0x30]; unsigned lastNumber; };
extern __declspec(thread) TLSBLOCK tls_0;
#include "accessors.h"
CHECKED_READ(capacity)
// @ 0x10158480 forced 0,7,8,9,10,12/1,2,3,4,5,6,11; frame align pad
void SsaOptPushDef(Tuple *t, SSA_CONTEXT context, Tuple *leaf, int value)
{
    if (context == SSA_ONE && !(leaf->flags & 1) && t->kind != 0x17) {
        Tuple *def = leaf->prev;
        if (def && (def->ssaKind != 2 || def->prev->opcode != 0x529))
            leaf->prev = 0;
    }
    if (!leaf->ssaKind) {
        leaf->set_ssa_DefNo(++tls_0.lastNumber);
        leaf->ssaKind = context;
        if (context == SSA_TWO)
            leaf->prev = t;
        if (tls_0.lastNumber >= tls_0.capacity)
            SsaRealloc(Read_capacity(&tls_0), 1);
    }
    tls_0.values[leaf->defNo] = value;
}
