// Additional bgi.obj helpers.
#include "fleet/bgi_s028.h"

// @ 0x101c88b0 forced 0,1,2,4,5,6,3,7,8
int IsVolatileAddr(Tuple *t)
{
    if (t->kind == 6 && t->src && (t->src->field_1c & 0x100))
        return 1;
    if (t->kind == 6 && t->dst && (t->dst->field_1c & 0x100))
        return 1;
    return 0;
}

// InsertGuardAfter (0x101c7430) and BGIAllocateUnsafeLocal (0x101c4010) are in bgi/insertguard_ltcg.cpp: they need the
// whole-program link.
