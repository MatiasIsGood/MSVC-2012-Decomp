// Whether two calls run the same destructor over the same object.
#include "accessors.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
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
    __int64 value;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static tagSYMBOL *GetCallFeSym(Tuple *);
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
CHECKED_READ(kind)
static __forceinline Tuple *Read_next(Tuple *leaf) { return *(Tuple *volatile *)&leaf->next; }
CHECKED_READ(sym)
CHECKED_READ(def)
CHECKED_READ(src)
CHECKED_READ(value)
// The tuple that defines the operand's symbol, and the constant or address it was given.
static __forceinline Tuple *DefOf(Tuple *leaf) { return Read_def(Read_sym(leaf)); }
static __forceinline Tuple *ValueOf(Tuple *leaf) { return Read_src(DefOf(leaf)); }
// Whether another operand follows.
static __forceinline bool HasNext(Tuple *leaf) { return leaf->next != 0; }
// @ 0x10167260 forced 0,1,2,3,4,13,12,5,7,8,9,10,11,6
bool CompareDestructors(Tuple *a, Tuple *b)
{
    if (Tuple::GetCallFeSym(a) != Tuple::GetCallFeSym(b))
        return false;
    Tuple *x = a->src;
    Tuple *y = b->src;
    if (ValueOf(Read_next(x))->sym != ValueOf(Read_next(y))->sym)
        return false;
    x = Read_next(x);
    if (!HasNext(x))
        return Read_next(y)->next == 0;
    y = Read_next(y);
    if (!HasNext(y))
        return x->next == 0;
    if (Read_value(ValueOf(Read_next(x))) != Read_value(ValueOf(Read_next(y))))
        return false;
    x = Read_next(x);
    y = Read_next(y);
    if (Read_value(ValueOf(Read_next(x))) != Read_value(ValueOf(Read_next(y))))
        return false;
    if (ValueOf(Read_next(Read_next(x)))->sym != ValueOf(Read_next(Read_next(y)))->sym)
        return false;
    return true;
}
