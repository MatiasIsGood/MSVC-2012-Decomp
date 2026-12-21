#include "tuple.h"
struct tagSYM {
    unsigned field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    tagSYM *base;
};
extern __declspec(thread) int tls_123f4, tls_dce0;

// @ 0x10113340 open 87% regalloc: forcing the TLS base to edx removes the reload of ecx for QuerySideEffectHelper; the original copies kind from al to cl for the dispatch
unsigned char MscUnsafeQuestionArmLeaf(Tuple *t)
{
    if (tls_123f4 && ((t->flags & 0x80) || t->type.BaseType() == 6 || t->type.BaseType() == 7))
        return 1;
    unsigned char kind = t->kind;
    switch (kind) {
    case 0: case 1: case 2: case 3: case 4:
        if (tls_dce0 && (kind == 1 || kind == 2)) {
            tagSYM *sym = t->sym;
            if (sym->base->symbol && sym->kind == 4)
                return 1;
        }
        return (t->operandFlags >> 8) & 1;
    case 5: case 6: {
        unsigned char unsafe = 0;
        // The flag is tested in the second byte, not with a full-width mask.
        if (Tuple::QuerySideEffectHelper(t, 1) || !(((unsigned char *)&t->field_3c)[1] & 1))
            unsafe = 1;
        return unsafe;
    }
    }
    return 0;
}
