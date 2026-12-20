#include "regions.h"

// @ 0x101146f0 forced 0,2,18,19,20,21,22,23,24,25,33,34,26,27,28,29,30,31,32~,1,3,4,6,7,8,10,11,17,12,13,14,15,16,5,9~
unsigned char RgnMdFindChildFlags(tagREGION *r, unsigned char flags)
{
    if (r->kind == 8)
        return 3;
    for (RegionList *p = r->children; p; p = p->next) {
        tagREGION *child = p->region;
        if (child->kind == 3 && (child->handlerKind == 2 || child->handlerKind == 0))
            flags |= 2;
        if (child->kind == 3 && (child->handlerKind == 2 || child->handlerKind == 1))
            flags |= 1;
        if (flags != 3 && child->kind != 6 && child->kind != 5 && child->kind != 7 && child->kind != 8)
            flags = RgnMdFindChildFlags(child, flags);
    }
    if (!(flags & 2)) {
        tagSTATETABLE *table = 0;
        if (r->kind == 2 && r->states.count)
            table = &r->states;
        else if ((r->kind == 7 || r->kind == 6 || r->kind == 5 || r->kind == 8) && r->funcletStates.count)
            table = &r->funcletStates;
        if (table) {
            for (int i = 0; !(flags & 2) && i < table->count; ++i) {
                tagREGION *state = table->entries[i].region;
                if (state && state->kind == 7)
                    flags |= 2;
            }
        }
    }
    return flags;
}
