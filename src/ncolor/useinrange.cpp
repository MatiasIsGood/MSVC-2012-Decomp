// A use contributes either endpoint of its position pair.
#include "fleet/ncolor_s003.h"

struct tagSYM {
    char pad_0[0xc];
    int field_c;
    char pad_10[0x14];
    int size;
    int offset;
};

struct PhysregUse {
    PhysregUse *next;
    int field_4;
    unsigned first;
    unsigned last;
};

struct PhysregLink {
    PhysregLink *next;
    char pad_4[0xc];
    PhysregUse *uses;
    char pad_14[8];
    tagSYM *sym;
};

struct tagNCOLLIFETIME {
    char pad_0[8];
    PhysregLink *links;
};

// @ 0x100c92a0 forced 0,17,18,1,2,3,14,15,4,7,13,8,10,12,9,16,11~,5,6~
int NColPhysregUseInRange(tagNCOLLIFETIME *life, tagSYM *sym, unsigned start, unsigned end)
{
    for (PhysregLink *link = life->links; link; link = link->next) {
        tagSYM *s = link->sym;
        if (!s || s->field_c != sym->field_c)
            continue;
        if (s != sym && (s->offset >= sym->offset + sym->size ||
                         sym->offset >= s->offset + s->size))
            continue;
        for (PhysregUse *u = link->uses; u; u = u->next) {
            if (u->first <= end && u->first >= start)
                return 1;
            if (u->last <= end && u->last >= start)
                return 1;
        }
    }
    return 0;
}
