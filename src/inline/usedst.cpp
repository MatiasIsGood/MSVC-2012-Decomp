// Replacing a call's result by the expression it forwards.
#include "inlcommon.h"
#include "accessors.h"

CHECKED_READ(type)

extern unsigned __fastcall iltype(TupleType t);
extern tagSYMBOL *__fastcall newname(unsigned t, unsigned n);
extern Tuple *__fastcall MakeUserVar(tagSYMBOL *s);
extern TupleType Flqnan;
void __fastcall InsertAfter(Tuple *where, Tuple *t);

// @ 0x10197c30 open 81% regalloc: the original keeps the call tuple in esi, the forwarded tuple in ebx and the input in
// edi; the build assigns those to esi, edi and ebx. The substitute/cold block placement differs as well.
tagSYM *__fastcall UseCallDst(Tuple *a, Tuple **out, Tuple *c, tagTUPLELIST **marks)
{
    Tuple *dst = a->dst;
    if (((1u << dst->kind) & 6) == 0)
        return 0;
    if (!*(void **)((char *)dst->field_24 + 0x18))
        return 0;
    Tuple *seen = 0;
    Tuple *found = Tuple::FindUse(a, &seen);
    if (*(unsigned char *)((char *)seen + 0x1c) & 0x80)
        return 0;
    if (found->opcode != 0x510)
        return 0;
    Tuple *q = found->dst;
    if (q->kind != 2)
        return 0;
    if (!TupleType::EquivType(Read_type(dst), Read_type(found)))
        return 0;
    tagSYM *qs = (tagSYM *)q->field_24;
    unsigned char k = *(unsigned char *)((char *)qs + 8);
    if (*(unsigned char *)((char *)qs + 9) & 2) {
        if (k != 6 && KilledOrRefdBetween(q, c, 0))
            return 0;
    } else if (k == 4) {
        if (KilledOrRefdBetween(q, *out, a))
            return 0;
        if (KilledOrRefdBetween(q, a, found))
            return 0;
        if (*(unsigned char *)((char *)qs + 8) != 3) {
            SymFree((tagSYM *)seen->field_24);
            Tuple::Free(dst);
            a->dst = 0;
            WrnUpdateMarklist(marks, found, 0);
            Tuple::Remove(found);
            return qs;
        }
    }

    tagSYM *def = *(tagSYM **)((char *)qs + 0xc);
    if (!*(int *)((char *)def + 0x10)) {
        int bits = *(int *)&q->type;
        if ((bits & 0x1f000) == 0x5000) {
            *out = Tuple::MakeFloatConst(Flqnan, &bits);
        } else {
            tagSYMBOL *sym = newname(iltype(*(TupleType *)&bits), bits & 0xfff);
            Tuple *uv = Tuple::MakeUserVar(sym);
            *out = Tuple::MakeUnary(0x510, *(TupleType *)&bits, q, uv, InsertAfter, uv);
        }
    }
    return qs;
}
