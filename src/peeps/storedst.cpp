// build: ltcg
// Store destination compared with the second source, SSA peepholes.
// The whole-program link knows that MscIsTupCopy does not read its second argument, so the calls leave edx alone;
// the body below stands in for it (the same body as in color/subsumeglobregs_101bc2a0.cpp).
#include "tuple.h"

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) ||
        TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = (type.bits >> 12) & 31;
    return kind >= 12 && kind <= 14 && (type.bits & 0xfff) <= 16;
}

__declspec(noinline) int __fastcall MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!CopyOperandType(t->src->type) || !CopyOperandType(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return (t->type.bits & 0xfff) < 16;
    default:
        return 0;
    }
}

// @ 0x101998f0 forced 0,2,3,4,5,6,8,9,10,12,13,14,15,11,1,7; reg p edi; reg t208 ecx
int __fastcall PpIsStoreDstSameAsSrc2(Tuple *t)
{
    int one = 1;
    Tuple *p = t->src->next;
    if (p->kind != one)
        return 0;
    int sym = p->field_24;
    Tuple *s = t->next;
    if (!s)
        return 0;
    if (!(s->flags & one))
        return 0;
    if (!MscIsTupCopy(s, 0))
        return 0;
    if (s->dst->kind != one)
        return 0;
    if (s->dst->field_24 == sym)
        return 1;
    s = s->next;
    if (!s)
        return 0;
    if (!(s->flags & one))
        return 0;
    if (!MscIsTupCopy(s, 0))
        return 0;
    if (s->dst->kind != one)
        return 0;
    return s->dst->field_24 == sym;
}
