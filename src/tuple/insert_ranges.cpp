#include "tuple.h"

// All calls in the linked image leave the tail to be found here.
// @ 0x101acd70 open 100% schedule: even a volatile next load is duplicated before the loop; a do-while with a separate cursor copies list to eax and tests at the bottom
void Tuple::InsertListBefore(Tuple *where, Tuple *list, Tuple *)
{
    Tuple *tail = list;
    while (Tuple *next = tail->next)
        tail = next;
    Tuple *before = where->prev;
    tail->next = where;
    where->prev = tail;
    list->prev = before;
    before->next = list;
}

// @ 0x100bd910 forced 0,1,3,4,5,6,7,2; counts entry=1000 bi@9.0=0:0:0 fill; speed off
void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    if (!tail) {
        tail = list;
        while (Tuple *next = tail->next)
            tail = next;
    }
    tail->next = after;
    after->prev = tail;
}
