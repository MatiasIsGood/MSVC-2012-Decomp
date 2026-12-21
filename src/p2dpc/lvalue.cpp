#include "fleet/p2dpc_s016.h"

// @ 0x10230d10 exact
void DPCCodeEmitter::GenLvalue(Tuple *t)
{
    Tuple *inner = t->dst;                         // 0x34
    unsigned mask = 1U << inner->kind;
    Tuple *p0 = (Tuple *)inner->field_24;
    if ((mask & 6) != 0 && p0->prev != 0)
        GenVarDecl(inner, 0);
    GenVarUse(inner, 0, 0, 0);
}
