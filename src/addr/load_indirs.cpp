#include "tuple.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(next)

// @ 0x10064330 open 91% regalloc: with `prio _second$1 first; reg _second$1 eax` only block order and the copy of the second operand to edx are left, which the original makes before it loads the type
void LoadIndirs(Tuple *t)
{
    if (t->src->kind == 6) {
        Tuple *load = Tuple::MakeTmpUnary(0x13b, t->src->type, t->src, Tuple::InsertBefore, t);
        Tuple *old = t->src;
        Tuple::ReplaceAndUnlinkSrc(t, old, load->dst);
        Tuple::Free(old);
    }
    if (Read_kind(Read_next(t->src)) == 6) {
        Tuple *second = Read_next(t->src);
        Tuple *load = Tuple::MakeTmpUnary(0x13b, second->type, second, Tuple::InsertBefore, t);
        Tuple::ReplaceSrc(t, t->src->next, load->dst);
    }
}
