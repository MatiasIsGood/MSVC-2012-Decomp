// Compare two tuple leaves.
#include "tuple.h"

// @ 0x100a2480 open 9%
int __fastcall SymCmpSym(tagSYM *a, tagSYM *b);

int __fastcall Tuple::CmpLeafs(Tuple *a, Tuple *b)
{
    if (a == b)
        return 0;
    if (a == 0)
        return -1;
    if (b == 0)
        return 1;
    unsigned char ka = a->kind;
    unsigned char kb = b->kind;
    if (ka != kb)
        return (int)ka - (int)kb;
    if (a->type.bits != b->type.bits)
        return (int)a->type.bits - (int)b->type.bits;
    if (ka == 2)
        return SymCmpSym(a->sym, b->sym);
    return 0;
}
