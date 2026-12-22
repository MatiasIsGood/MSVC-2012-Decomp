// Separates the registers that an instruction's memory operands use from its own operands.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) { bits = other.bits; }
};
class Tuple;
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
    void *hash;
};
class Tuple {
public:
    int field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[8];
    unsigned flags;
    char field_20[4];
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;
    static void DetachInstrMemRefRegs(Tuple *t);
};
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline int InSigned(signed char kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
// @ 0x100b9780 forced 0,4,5,6,8,9,11,12,13,1,3,7,10,2
void Tuple::DetachInstrMemRefRegs(Tuple *t)
{
    for (Tuple *dst = t->dst; dst; dst = dst->next) {
        if (InSigned(dst->kind, 0x60))
            dst->flags |= 0x8000;
    }
    Tuple *prev = 0;
    Tuple *next;
    for (Tuple *src = t->src; src; src = next) {
        next = src->next;
        if (InSigned(src->kind, 0x60))
            src->flags |= 0x8000;
        if (In(src->kind, 0xffe) && src->flags & 0x80) {
            prev->next = next;
            src->next = 0;
        } else {
            prev = src;
        }
    }
}
