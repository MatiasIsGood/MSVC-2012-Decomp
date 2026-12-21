#include "fleet/p2dpc_s016.h"

// @ 0x10230d10 open 100% schedule: shrinkwrap off restores all saves, but xor ebx,ebx stays after the field_24 load instead of preceding test al,6.
void DPCCodeEmitter::GenLvalue(Tuple *t)
{
    Tuple *inner = t->dst;                         // 0x34
    unsigned mask = 1U << inner->kind;
    int zero = 0;
    Tuple *p0 = (Tuple *)inner->field_24;
    if ((mask & 6) != 0 && p0->prev != (Tuple *)zero) {
        GenVarDecl(inner, zero);
        GenVarUse(inner, zero, zero, zero);
    }
}
