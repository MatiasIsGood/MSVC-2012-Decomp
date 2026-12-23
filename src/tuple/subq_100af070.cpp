// Compare two instruction tuples.
#include "tuple.h"

// @ 0x100af070 open 3% partial: only the identity and opcode/kind comparisons are reproduced; the leaf and source/destination walks are not
int __fastcall Tuple::CmpInstrs(Tuple *a, Tuple *b)
{
    if (a == b)
        return 0;
    if (a->opcode != b->opcode)
        return 1;
    if (a->kind != b->kind)
        return 1;
    return 0;
}
