// build: /Ob1
#include "tuple.h"

// @ 0x101a85e0 exact
Tuple *Tuple::GetListHead(Tuple *t)
{
    Tuple *head = 0;
    for (; t; t = t->prev)
        head = t;
    return head;
}

// @ 0x10178970 exact
Tuple *Tuple::GetListTail(Tuple *t)
{
    Tuple *tail = 0;
    for (; t; t = t->next)
        tail = t;
    return tail;
}

// Only the forward links are used in this list.
// @ 0x101516f0 exact
Tuple *Tuple::ReverseList(Tuple *list)
{
    Tuple *head = 0;
    while (list) {
        Tuple *node = list;
        list = node->next;
        node->next = head;
        head = node;
    }
    return head;
}

// @ 0x100b8a80 exact
void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// @ 0x100db600 exact
void Tuple::InsertAfter(Tuple *where, Tuple *t)
{
    t->next = where->next;
    where->next = t;
    t->prev = where;
    t->next->prev = t;
}

// @ 0x100a8b50 forced 0,1,5,3,4,2; reg t153 ecx; reg _after$1 eax
void Tuple::InsertListAfter(Tuple *where, Tuple *list)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    for (; list->next; list = list->next)
        ;
    list->next = after;
    after->prev = list;
}

// @ 0x10112700 exact
void Tuple::MoveBefore(Tuple *where, Tuple *t)
{
    Unlink(t);
    InsertBefore(where, t);
}

// @ 0x10047d40 exact
void Tuple::MoveAfter(Tuple *where, Tuple *t)
{
    Unlink(t);
    InsertAfter(where, t);
}

// @ 0x10186340 exact
void Tuple::SwapSrcs(Tuple *t)
{
    Tuple *first = t->src;
    Tuple *second = first->next;
    Tuple *rest = second->next;
    t->src = second;
    second->next = first;
    first->next = rest;
}
