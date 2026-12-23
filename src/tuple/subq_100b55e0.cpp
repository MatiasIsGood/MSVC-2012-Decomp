// @ 0x100b55e0 open 82%
// Tuple::AreSameFinalLeaf: whether two tuples are the same leaf operand.
// Tuple::AreSameFinalLeaf(Tuple *, Tuple *) from tuple.obj.
#include "tuple.h"

int SymCmpSym(tagSYM *a, tagSYM *b);
unsigned char SbvCmp(void *a, void *b);

unsigned char Tuple::AreSameFinalLeaf(Tuple *a, Tuple *b)
{
    if (a == 0)
        return b == 0;
    if (b == 0)
        return 0;
    if (a->kind != b->kind)
        return 0;
    if (!a->type.IsCompatibleWith(b->type))
        return 0;
    switch (a->kind) {
    case 1:
        if (a->reg != b->reg)
            return 0;
        if (a->reg != 0)
            return 1;
        return SymCmpSym(a->sym, b->sym) == 0;
    case 2:
        return a->reg == b->reg && a->indirectSym == b->indirectSym;
    case 3:
        if (a->indirectSym != b->indirectSym)
            return 0;
        if (a->field_38 != b->field_38)
            return 0;
        if ((a->operandFlags ^ b->operandFlags) & 0x1c00)
            return 0;
        if ((a->operandFlags ^ b->operandFlags) & 0xf)
            return 0;
        if (!AreSameFinalLeaf(a->src, b->src))
            return 0;
        return AreSameFinalLeaf(a->dst, b->dst);
    case 4:
        return a->sym == b->sym;
    case 5:
        return SymCmpSym(a->sym, b->sym) == 0;
    case 0xb:
        return SbvCmp(a->sym, b->sym);
    case 6: case 7: case 8: case 9: case 10:
    default:
        return 0;
    }
}
