// SmdDeleteHalfInit: drops the assignment that half-initialises a register.
#include "tuple.h"

struct tagSYM {
    char field_0[0x18];
    Tuple *def;              // 0x18
    char field_1c[0xc];
    int field_28;            // 0x28
    char field_2c[0xd];
    unsigned char field_39;  // 0x39
};

static __forceinline int IsRegKind(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10143120 open 92%
Tuple *__fastcall SmdDeleteHalfInit(Tuple *t)
{
    Tuple *src = t->src;
    Tuple *result = t->prev;
    if (!src)
        return result;
    for (src = src->next; src && (src->operandFlags & 0x80); src = src->next)
        ;
    if (!src)
        return result;
    if (!IsRegKind(src))
        return result;
    tagSYM *sym = src->sym;
    if (!sym->def)
        return result;
    if (0x40 - sym->field_39 > 8)
        return result;
    Tuple *dst = t->dst;
    if (dst->kind != 1)
        return result;
    if (dst->sym->field_28 != 0)
        return result;
    if (dst->field_28 != src->field_28)
        return result;
    Tuple *def = sym->def;
    if (def->opcode != 0x510)
        return result;
    if (def->src->kind != 7)
        return result;
    if (def->dst->sym->field_28 != 0)
        return result;
    if (def == result)
        result = def->prev;
    Tuple::Remove(def, 0);
    Tuple::RemoveSrc(t, src);
    return result;
}
