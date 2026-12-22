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

static __forceinline void MarkReferences(Tuple *r)
{
    for (; r; r = r->next) {
        if (!((1u << r->kind) & 0xe))
            continue;
        RefNode *q = ((AsmSym *)r->field_24)->node;
        if (q->kind == 7 || q->kind == 8 || (q->flags & 2)) {
            tagSYMBOL *sym = q->sym;
            if (sym->kind == 1) {
                unsigned pas = SSGetPASIndex(sym);
                SbvSetBit(tls_ebfc, pas);
            }
        }
    }
}

// @ 0x101cce10 open 89% frame: tuple save and TLS addressing differ in the two operand loops
void __fastcall ProcessAsmReferencedBySym(Tuple *t)
{
    for (; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            MarkReferences(t->src);
            MarkReferences(t->dst);
        }
    }
}
