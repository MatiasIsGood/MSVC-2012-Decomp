// build: ltcg
// Replace a removed instruction in the position table and redirect every
// reference to it in the allocator's list. Optionally drop its register uses.
#include "tuple.h"

struct tagSYM {
    char pad_0[0xc];
    tagSYM *home;
    char pad_10[0x28];
    unsigned candidate;
};
struct tagNCOLLIFETIME {
    char pad_0[0x5c];
};
struct AllocatorState {
    char pad_0[0xf638];
    tagNCOLLIFETIME *lifetimes;
};
struct TupleRefs {
    TupleRefs *next;
    int field_4;
    Tuple *field_8;
    Tuple *field_c;
    Tuple *field_10;
};

extern TupleType g_103fa320;
extern __declspec(thread) AllocatorState tls_8;
extern __declspec(thread) TupleRefs *tls_f6d4;
extern __declspec(thread) Tuple **tls_f654;
void NColRemoveRegionUse(tagNCOLLIFETIME *, unsigned);

// @ 0x100b98f0 open 86% regalloc: thread state and the source loop use different registers
void NColTupRemove(Tuple *t, unsigned position, int removeUses)
{
    if (removeUses) {
        for (Tuple *src = t->src; src; src = src->next) {
            if (src->kind == KIND_REG && !src->reg)
                NColRemoveRegionUse(&tls_8.lifetimes[src->sym->home->candidate], position);
        }
    }

    Tuple *replacement = Tuple::MakeExcept(0x577, g_103fa320);
    for (TupleRefs *r = tls_f6d4; r; r = r->next) {
        if (r->field_c == t)
            r->field_c = replacement;
        if (r->field_10 == t)
            r->field_10 = replacement;
        if (r->field_8 == t)
            r->field_8 = replacement;
    }
    replacement->line = t->line;
    replacement->prev = t->prev;
    t->prev = replacement;
    replacement->next = t;
    replacement->prev->next = replacement;
    Tuple::Remove(t, 0);
    tls_f654[position] = replacement;
}
