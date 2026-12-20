// build: ltcg
#include "analysis_types.h"
void WrnInsertWarnPragmas(tagFUNC *);

// The linked Remove does not read its second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    Tuple *prev = t->prev;
    prev->next = t->next;
    t->next->prev = prev;
    Free(t);
}

// @ 0x10097bc0 forced 0,1,2,3,4,15,16,12,13,14,9,11,5,7,8,6,10; speed off
void WrnCanonicalizeWarnPragmas(tagFUNC *func)
{
    int depth = 0, otherDepth = 0;
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        switch (t->opcode) {
        case 0x5a3:
            if (++depth > 1)
                Tuple::Remove(t, 0);
            break;
        case 0x5a4:
            if (depth > 1)
                Tuple::Remove(t, 0);
            --depth;
            break;
        case 0x5a7:
            if (++otherDepth > 1)
                Tuple::Remove(t, 0);
            break;
        case 0x5a8:
            if (otherDepth > 1)
                Tuple::Remove(t, 0);
            --otherDepth;
            break;
        }
    }
    WrnInsertWarnPragmas(func);
}
