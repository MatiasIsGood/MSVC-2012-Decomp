// build: ltcg /Ob1
#include "operand_lists.h"

// @ 0x1004b660 forced 0,1,2,3,5,4; conv ?CopyOneUnique@Tuple@@SIPAV1@PAV1@0@Z dead=1
Tuple *Tuple::CopyUniqueTupleList(Tuple *list, Tuple **last)
{
    Tuple *tail = CopyOneUnique(list, 0);
    Tuple *head = tail;
    for (list = list->next; list; list = list->next) {
        Tuple *copy = CopyOneUnique(list, 0);
        tail->next = copy;
        copy->prev = tail;
        tail = tail->next;
    }
    if (last)
        *last = tail;
    return head;
}

// Keep Remove visible to LTCG so it can discard the unused second argument.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x10086fc0 forced 0,1,2,3,4,5,9,10,8,6,7; frame align pad
void Tuple::RemoveRange(Tuple *first, Tuple *end)
{
    while (first != end) {
        Tuple *next = first->next;
        switch (first->kind) {
        case 0x11: RemoveBranch(first); break;
        case 0x13: RemoveSwitch(first); break;
        case 0x19: break; // Keep block headers.
        case 0x1a: RemoveLabel(first); break;
        default: Remove(first, 0); break;
        }
        first = next;
    }
}
