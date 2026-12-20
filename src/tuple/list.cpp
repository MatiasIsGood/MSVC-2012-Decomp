// Walking and editing the instruction list.
#include "tuple.h"

// @ 0x10111510 exact
void Tuple::InsertBefore(Tuple *where, Tuple *t)
{
    t->prev = where->prev;
    where->prev = t;
    t->next = where;
    t->prev->next = t;
}

// @ 0x1019ef00 exact
Tuple *Tuple::InsertSrc2(Tuple *instr, Tuple *leaf)
{
    leaf->next = instr->src->next;
    instr->src->next = leaf;
    return leaf;
}

// @ 0x101a0160 exact
void Tuple::ClearLinenumbers(Tuple *first, Tuple *end)
{
    for (; first != end; first = first->next)
        first->line = 0;
}

// The operand in front of `leaf` in a list of operands.
// @ 0x1004cd00 forced 0,3,1,4,2
Tuple *Tuple::FindLeafPrev(Tuple *list, Tuple *leaf)
{
    Tuple *prev = 0;
    while (list && list != leaf) {
        prev = list;
        list = list->next;
    }
    return prev;
}

// @ 0x101e74b0 exact
Tuple *Tuple::FindNextInstrSegment(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->opcode == 0x59f)     // the segment ends here: no instruction in it
            return 0;
    }
    return 0;
}

// @ 0x100b4520 forced 0,4,1,6,2,3,5
Tuple *Tuple::FindPrevLabelOrInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_LABEL)
            return t;
    }
    return 0;
}

// The next tuple of the given kind, if the block does not end first.
// @ 0x10047160 forced 0,4,1,2,6,5,3
Tuple *Tuple::FindNextBB(Tuple *t, unsigned char kind)
{
    for (t = t->next; t; t = t->next) {
        if (t->kind == KIND_BLOCK)
            return 0;
        if (t->kind == kind)
            return t;
    }
    return 0;
}
