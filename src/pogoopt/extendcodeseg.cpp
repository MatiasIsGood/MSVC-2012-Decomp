// build: ltcg
// Extend a code-segment pragma after a tuple (pogoopt.obj).
#include "tuple.h"

// Real body of Tuple::FindPrevPragmaEBB (0x101e7520, src/tuple/ops.cpp): never clobbers edx,
// so LTCG keeps the 0x5a0 opcode constant in edx across the call.
__declspec(noinline) Tuple *Tuple::FindPrevPragmaEBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        unsigned char k = t->kind;
        if (k == KIND_LABEL)
            return 0;
        if (k == 0x16)
            return t;
    }
    return 0;
}

// @ 0x10214220 forced frame align pad
int __fastcall PogoOptExtendCodesegAfterTuple(Tuple *t)
{
    const int op = 0x5a0;
    Tuple *p = t;
    while ((p = Tuple::FindPrevPragmaEBB(p)) != 0 && p->opcode != op) { }
    if (!p || !t->next || t->next->opcode == op)
        return 0;
    Tuple *n = Tuple::MakePragma(op);
    n->field_28 = p->field_28;
    n->line = p->line;
    Tuple::InsertAfter(t, n);
    return 1;
}
