// Regions: lookups and the tree that sorts them by length.
#include "fleet/ncolor_main.h"

// @ 0x10222210 exact
tagNCOLTRANSFERSPILL *NColGetTransferSpillCode(tagNCOLTRANSFERSPILL *list, unsigned block)
{
    for (; list; list = list->next) {
        if (list->block == block)
            return list;
    }
    return 0;
}

// Is the value used anywhere in [first, last]?
// @ 0x100c6910 forced 0,1,2,3,4,6,5,7
int NColUsesInWindow(tagNCOLREGION *region, unsigned first, unsigned last)
{
    for (NCOLUSE *u = region->uses; u; u = u->next) {
        unsigned position = u->position;
        if (position >= first)
            return last >= position;
    }
    return 0;
}

// @ 0x100c8770 forced 0,1,2,3,5,7,8,6,4; counts entry=1000 bi@1.0=0:0:0 fill; speed off
void NColTreeSortByRange(tagNCOLREGION **root, tagNCOLREGION *region)
{
    for (;;) {
        tagNCOLREGION *r = *root;
        if (!r) {
            *root = region;
            return;
        }
        unsigned mine = region->end - region->start, theirs = r->end - r->start;
        if (mine > theirs)
            root = &r->shorter;
        else if (mine < theirs)
            root = &r->longer;
        else
            root = region->order > r->order ? &r->shorter : &r->longer;
    }
}

// @ 0x101874a0 forced 0,3,4,1,2,5,6,7
int NColHasComponents(Tuple *instr)
{
    for (Tuple *t = instr->src; t; t = t->next) {
        if (t->kind == KIND_REG)
            return 1;
    }
    return 0;
}

// @ 0x1009cbb0 open
int NColMdGetRegClassIndexFromType(TupleType type)
{
    int base = type.BaseType(), index;
    if (base <= 3)
        index = 0;
    else if (base == 5)
        index = 2;
    else if (base == 6)
        index = 0;
    else if (base > 14)
        index = 2;
    else
        index = 1;
    return index;
}

extern __declspec(thread) NCOLDDS tls_f6bc;           // the end of the list
extern __declspec(thread) NCOLDDS *tls_f6cc;          // its first element

// @ 0x1017af60 forced 0,3,4,6,7,1,5,2
int NColDdsRemaining()
{
    for (NCOLDDS *d = tls_f6cc; d != &tls_f6bc; d = d->next) {
        if (d->pending)
            return 1;
    }
    return 0;
}
