#include "tuple.h"

struct tagSYM;
struct InstrSym { char pad[0x18]; Tuple *field_18; };

void __fastcall SymPromoteTmpvar(tagSYM *, int);

// The mask in a local keeps the original's and/je (docs/codegen.md, "A kind test").
static __forceinline int IsSymOrIndir(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Checked accessors: the original loads both links again for every use.
static __forceinline Tuple *InstrOf(InstrSym *s)
{
    __assume(s != 0);
    return s->field_18;
}
static __forceinline InstrSym *SymOf(Tuple *t)
{
    __assume(t != 0);
    return (InstrSym *)t->field_24;
}

// @ 0x101adfd0 forced frame align pad
Tuple *__fastcall LurChangeToTempVar(Tuple *a, Tuple *b)
{
    Tuple *next;
    for (Tuple *t = a->src; t; t = next) {
        next = t->next;
        if (IsSymOrIndir(t) && InstrOf(SymOf(t)) && Tuple::CmpInstrs(InstrOf(SymOf(t)), b) == 0) {
            Tuple *tmp = Tuple::MakeTmpVar(t->type);
            SymPromoteTmpvar((tagSYM *)tmp->field_24, 1);
            Tuple::MakeUnary(0x510, t->type, tmp, t, Tuple::InsertBefore, a);
            Tuple::ReplaceSrc(a, t, tmp);
            return tmp;
        }
    }
    return 0;
}
