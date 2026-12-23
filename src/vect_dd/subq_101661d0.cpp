// DD_SecondaryIVIncrementedProperly from vect_dd.obj: is the secondary induction variable of a
// candidate incremented properly?
#include "pool.h"

struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *field_0;                  // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    int line;                       // 0x20
    union { tagSYM *sym; unsigned char size; };              // 0x24
    union { int field_28; tagSYM *reg; };                    // 0x28
    union { int field_2c; tagSYM *indirect; };               // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // 0x18
};

class DataDependence {
    static Tuple *__fastcall DD_SecondaryIVIncrementedProperly(Tuple *, Tuple *, Tuple **);
};

// @ 0x101661d0 open 91%
Tuple *__fastcall DataDependence::DD_SecondaryIVIncrementedProperly(Tuple *t, Tuple *use, Tuple **out)
{
    if (!((1 << t->type.BaseType()) & 0x1e))
        return 0;
    Tuple *def = 0;
    for (Tuple *p = t->src; p; p = p->next) {
        Tuple *prev = p->prev;
        if (!prev || !prev->prev)
            return 0;
        prev = prev->prev;
        if (prev->opcode != 0x510)
            return 0;
        Tuple *src = prev->src;
        if (!((1 << src->kind) & 6))
            return 0;
        if (!src->sym->def || src->sym->def->opcode != 0x52c)
            return 0;
        def = src->sym->def;
        *out = prev;
        use = def;
    }
    if (!def)
        return 0;
    Tuple *found = 0;
    Tuple *last = 0;
    for (Tuple *q = def->src; q; q = q->next) {
        if (q->kind == 7)
            {
            if (*(__int64 *)&q->field_28 > 0)
                found = q;
            }
        else if (q->kind == 2 && q->prev && q->prev->prev == t && q->prev->prev)
            last = q;
        else if (*(__int64 *)&q->field_28 > 0)
            found = q;
    }
    if (!found || !last)
        return 0;
    return def;
}
