// build: ltcg
// Removing a label tuple when nothing uses it.
#include "tuple.h"

unsigned char __fastcall FgCanRemoveLabel(Tuple *t);

// Defined here (the body of fg/coalesce.cpp) so the whole-program link knows Unlink leaves its argument in ecx:
// the original calls Free right after it with no reload.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// @ 0x10048d00 forced 0,1,2,3,6,7,8,9,4,5
unsigned char __fastcall FgRemoveLabelIfUnused(Tuple *t)
{
    Tuple *a = t->src;
    if (a) {
        Tuple *c = (Tuple *)a->type.bits;
        if (c && !a->next && c == t->prev) {
            if (c->opcode == 0x547) {
                Tuple::Unlink(c);
                Tuple::Free(c);
            }
        }
    }
    if (!FgCanRemoveLabel(t))
        return 0;
    Tuple::RemoveLabel(t);
    return 1;
}
