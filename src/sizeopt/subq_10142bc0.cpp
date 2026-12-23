// Size optimisation on a compare: shrink the comparison when the operands allow it.
#include "tuple.h"

extern __declspec(thread) int tls_123f4;

// @ 0x10142bc0 open 3% partial: only the entry guard, the compare tuple fetch and the base-type dispatch are reproduced; the actual resize rewrites are not
int __fastcall SzoResizeCmp(Tuple *a, Tuple *b)
{
    if (tls_123f4)
        return 0;
    Tuple *t = (Tuple *)b->field_24;
    t = t->prev;
    if (t->opcode != 0x53d)
        return 0;
    unsigned base = (t->type.bits >> 0xc) & 0x1f;
    switch (base) {
    case 5:
    case 0xf:
        break;
    case 0xc:
    case 0xd:
    case 0xe:
    default:
        return 0;
    }
    return 0;
}
