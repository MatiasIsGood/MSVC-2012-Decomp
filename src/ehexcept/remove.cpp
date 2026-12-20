// build: ltcg /Ob1
#include "flowblocks.h"

// Keep the list edit visible so the unused second argument drops out.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x10191530 forced 0,1,3,4,2; shrinkwrap off
void EhRemoveTuples(tagFUNC *func, unsigned long)
{
    Tuple *end = func->graph->last->last;
    for (Tuple *t = func->graph->first->marker->next; t != end; ) {
        Tuple *next = t->next;
        if (t->opcode == 0x54e)
            Tuple::Remove(t, 0);
        t = next;
    }
}
