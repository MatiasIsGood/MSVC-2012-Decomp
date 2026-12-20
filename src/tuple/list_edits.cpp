// build: ltcg /Ob1
#include "tuple.h"

// @ 0x10103e10 exact
void Tuple::UnlinkList(Tuple *first, Tuple *last)
{
    if (first->prev)
        first->prev->next = last->next;
    if (last->next)
        last->next->prev = first->prev;
    first->prev = 0;
    last->next = 0;
}

// @ 0x100a9fd0 forced frame align on; reg t131 edx; reg t133 edx
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x1004cf90 forced frame align pad
void Tuple::Replace(Tuple *old, Tuple *replacement)
{
    InsertBefore(old, replacement);
    if (old->kind != KIND_LABEL)
        Remove(old, 0);
    else
        RemoveLabel(old);
}

// @ 0x1007cda0 exact
void Tuple::RemoveBranch(Tuple *branch)
{
    FreeList(branch->condSetterList);
    branch->condSetterList = 0;
    Remove(branch, 0);
}

// @ 0x1008d660 exact
Tuple *Tuple::InlineTupList(Tuple *t)
{
    Tuple *list = t->inlineList;
    InsertListAfter(t, list, 0);
    t->inlineList = 0;
    Remove(t, 0);
    return list;
}

// Keep the splice.cpp helper visible so LTCG preserves the source across the call.
Tuple *Tuple::GetListTail(Tuple *t)
{
    Tuple *tail = 0;
    for (; t; t = t->next)
        tail = t;
    return tail;
}

// @ 0x10177fc0 forced 0,2,3,1
void Tuple::TransferDsts(Tuple *to, Tuple *from)
{
    Tuple *tail = GetListTail(to->dst);
    if (tail)
        tail->next = from->dst;
    else
        to->dst = from->dst;
    from->dst = 0;
}
