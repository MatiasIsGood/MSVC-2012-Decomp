// Whether a constant produced inside a region has to be materialised in a register.
// Improved over regconst.cpp: structure matches the original's fall-through from
// the kind-3 path into the kind-2 check, and tests kind against the flags word.
#include "tuple.h"

// The region record reached through Tuple::field_24.
struct tagRegBlock {
    unsigned char pad_0[8];
    unsigned char field_8;
    unsigned char pad_9[0x31];
    unsigned short field_3a;
};

// @ 0x1015d3f0 open 84% regalloc: keep kind in dl across both tests, test it against the flags word with `test dl, al`; c2 keeps kind in al, tests an immediate, and uses shr/and instead of test al,4
unsigned char LoptRegionConstRequiresReg(Tuple *t)
{
    unsigned char kind = t->kind;
    if (kind == 7)
        return 0;
    if (kind == 3) {
        unsigned char how = ((tagRegBlock *)t->sym)->field_8;
        if (how == 7)
            return 0;
        if (how == 8)
            return 0;
    }
    if (kind != 2)
        return 1;
    unsigned short flags = ((tagRegBlock *)t->sym)->field_3a;
    if (!(kind & flags))
        return 1;
    if (flags & 4)
        return 1;
    return 0;
}
