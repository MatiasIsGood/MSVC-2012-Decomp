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

// InsertGuardAfter (0x101c7430) is in bgi/insertguard_ltcg.cpp: it needs the whole-program link.

// @ 0x101c4010 open other: register allocation (ESI vs EDI for sym and alignment)
void BGIAllocateUnsafeLocal(tagSYMBOL *sym)
{
    tagSYM *info = SSGetBESym(sym);
    int size = info->sym->field_24;
    sym->flags |= 0x800;
    int align = 1 << (sym->field_40 >> 4);
    long t = allotemp(size, align);
    sym->field_18 = (int)t;
    InsertGuardAfter(sym, align);
}
