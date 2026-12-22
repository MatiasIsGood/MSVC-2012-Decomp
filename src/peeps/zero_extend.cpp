// Widening a zero-extended value when the defining instruction can be changed in place.
#include "peeps.h"
#include "accessors.h"

CHECKED_READ(kind)

// @ 0x1019bd80 open 79% other: the original shares the failure exit across many checks; a structured version keeps one
// exit per check and the compiler assigns the scratch registers differently.
Tuple *__fastcall PpZeroExtendPeep(Tuple *t)
{
    Tuple *dst = (Tuple *)t->dst;
    unsigned char dk = Read_kind(dst);
    if (!((1u << dk) & 6))
        return t->next;
    tagSYM *dsym = (tagSYM *)dst->sym;
    if (dsym->byte_8 != 3 || dsym->field_18)
        return t->next;
    tagSYM *counted = dsym->field_c;
    if (!counted || counted->field_44)
        return t->next;

    Tuple *src = (Tuple *)t->src;
    if (Read_kind(src) != 1)
        return t->next;
    tagSYM *ssym = (tagSYM *)src->sym;
    if (ssym->byte_8 != 3 || ssym->field_18)
        return t->next;
    if (!((1u << Read_kind(src)) & 6))
        return t->next;
    ssym = (tagSYM *)src->sym;
    if (ssym->byte_8 != 3 || ssym->field_18)
        return t->next;

    Tuple *u = t->prev;
    if (!u)
        return t->next;
    if (Read_kind(u) == 0x19)
        return t->next;
    if (!(u->flags & 1))
        return t->next;
    Tuple *found = (Tuple *)FindDstSym(u, ssym);
    if (!found)
        return t->next;

    unsigned long uop = (unsigned long)u->opcode;
    if (uop != 0x13b && !(uop > 0x15f && uop <= 0x162))
        return t->next;
    if (uop != (unsigned long)t->opcode) {
        Tuple *f = (Tuple *)found->sym;
        if ((f->type.bits & 0xfff) != (unsigned)(dsym->field_24 & 0xfff))
            return t->next;
    }
    Tuple *usrc = (Tuple *)u->src;
    if (Read_kind(usrc) == 7)
        return t->next;
    if (ItfKilledInRange(t, (Tuple *)t->prev, usrc))
        return t->next;

    int basetype = (dst->type.bits >> 12) & 0x1f;
    Init(&dst->type, (void *)(unsigned short)(dsym->field_24 & 0xfff), (void *)basetype, (void *)basetype);
    if ((int)dsym->field_24 < counted->field_40)
        return t->next;

    Tuple *tmp = (Tuple *)Copy(found, 0);
    PpRetypeTmpVar(tmp, dst->type);
    if (((unsigned short)u->type.bits & 0xfff) < (unsigned short)(found->type.bits & 0xfff)) {
        Tuple *c = (Tuple *)Copy(tmp, 0);
        ReplaceDstMemOpt(u, u->dst, c, 0);
    }
    unsigned long op = MapOpcode(PpZeroExtendPeepGetOpCode((unsigned short)usrc->type.bits & 0xfff));
    u->opcode = (int)op;
    u->type = t->type;
    u->opcode = (int)MapOpcode(0x13b);
    ReplaceSrcMemOpt(t, t->src, tmp, 0);
    return u;
}
