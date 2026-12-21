// Whether a constant produced inside a region has to be materialised in a register.
#include "tuple.h"

// The region record reached through Tuple::field_24.
struct tagRegBlock {
    unsigned char pad_0[8];
    unsigned char field_8;
    unsigned char pad_9[0x31];
    unsigned short field_3a;
};

unsigned char LoptRegionConstRequiresReg(Tuple *t)
{
    unsigned char kind = t->kind;
    if (kind == 7)
        return 0;
    if (kind == 3) {
        unsigned char how = ((tagRegBlock *)t->sym)->field_8;
        if (how == 7 || how == 8)
            return 0;
        return 1;
    }
    if (kind != 2)
        return 1;
    unsigned short flags = ((tagRegBlock *)t->sym)->field_3a;
    if (!(flags & 2))
        return 1;
    if (!(flags & 4))
        return 0;
    return 1;
}
