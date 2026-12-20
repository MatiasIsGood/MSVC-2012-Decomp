#include "tuple.h"

// @ 0x10064330 open 85% regalloc: the original reloads the second operand into eax and copies it to edx before loading its type
void LoadIndirs(Tuple *t)
{
    if (t->src->kind == 6) {
        Tuple *load = Tuple::MakeTmpUnary(0x13b, t->src->type, t->src, Tuple::InsertBefore, t);
        Tuple *old = t->src;
        Tuple::ReplaceAndUnlinkSrc(t, old, load->dst);
        Tuple::Free(old);
    }
    Tuple *second = t->src->next;
    if (second->kind == 6) {
        Tuple *load = Tuple::MakeTmpUnary(0x13b, second->type, second, Tuple::InsertBefore, t);
        Tuple::ReplaceSrc(t, t->src->next, load->dst);
    }
}
