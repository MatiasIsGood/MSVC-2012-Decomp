// Sink each store past its insertion point only if both halves of the range
// are free of intervening uses and definitions of the destination.
#include "fleet/tuple_s003.h"

struct DdsListNode {
    DdsListNode *next;                          // 0
    Tuple *tuple;                               // 4
    Tuple *where;                               // 8
    Tuple *first;                               // 0xc
    Tuple *end;                                 // 0x10
};

struct RegisterState { char pad_0[0xf6cc]; DdsListNode *stores; };
extern __declspec(thread) RegisterState tls_8;

Tuple *__fastcall ItfUseOrDefInRange(Tuple *first, Tuple *end, Tuple *probe);

// @ 0x1019dc60 forced 0,7,1,2,5,6,3,4
void __fastcall NColSinkStores()
{
    // Access the store list through the thread state. Keep its address in its own register.
    RegisterState *state = &tls_8;
    __assume(state != 0);
    for (DdsListNode *d = state->stores; d; d = d->next) {
        Tuple *t = d->tuple;
        if (ItfUseOrDefInRange(d->first, t->prev, t->dst))
            continue;
        if (ItfUseOrDefInRange(t->next, d->end, t->dst))
            continue;
        Tuple::Unlink(t);
        Tuple::InsertAfter(d->where, t);
    }
}
