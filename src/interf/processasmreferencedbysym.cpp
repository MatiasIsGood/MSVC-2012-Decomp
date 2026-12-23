// Walk source and destination references into the same assembly PAS set.
#include "fleet/tuple_s045.h"

struct tagSYMBOL {
    char pad_0[0x34];
    unsigned char kind;
};
struct RefNode {
    char pad_0[4];
    tagSYMBOL *sym;
    unsigned char kind;
    unsigned char flags;
};
struct AsmSym {
    char pad_0[0xc];
    RefNode *node;
};
extern __declspec(thread) tagBV *tls_ebfc;
unsigned __fastcall SSGetPASIndex(tagSYMBOL *sym);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}

struct AsmState {
    char field_0[0xebf4];
    tagBV *referenced;
};
extern __declspec(thread) AsmState tls_8;
static __forceinline void AddReferenced(unsigned pas)
{
    AsmState *state = &tls_8;
    __assume(state != 0);
    SbvSetBit(state->referenced, pas);
}

struct AsmBlock {
    char field_0[0xebfc];
    tagBV *referenced;
};
extern __declspec(thread) AsmBlock tls_0;
static __forceinline void MarkSources(Tuple *r)
{
    for (; r; r = r->next) {
        if (!In(r->kind, 0xe))
            continue;
        RefNode *q = ((AsmSym *)r->field_24)->node;
        if (q->kind == 7 || q->kind == 8 || (q->flags & 2)) {
            tagSYMBOL *sym = q->sym;
            if (sym->kind == 1) {
                AddReferenced(SSGetPASIndex(sym));
            }
        }
    }
}

static __forceinline void MarkDestinations(Tuple *r)
{
    for (; r; r = r->next) {
        if (!In(r->kind, 0xe))
            continue;
        RefNode *q = ((AsmSym *)r->field_24)->node;
        if (q->kind == 7 || q->kind == 8 || (q->flags & 2)) {
            tagSYMBOL *sym = q->sym;
            if (sym->kind == 1) {
                unsigned pas = SSGetPASIndex(sym);
                SbvSetBit(tls_0.referenced, pas);
            }
        }
    }
}

// @ 0x101cce10 forced frame align pad
void __fastcall ProcessAsmReferencedBySym(Tuple *t)
{
    for (; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            MarkSources(t->src);
            MarkDestinations(t->dst);
        }
    }
}
