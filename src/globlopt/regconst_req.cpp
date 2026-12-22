// Whether a constant produced inside a region has to be materialised in a register.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;                     // +08
    char field_9[0x31];
    unsigned short field_3a_0 : 1;          // +3a
    unsigned short field_3a_1 : 1;
    unsigned short field_3a_2 : 1;
};

// @ 0x1015d3f0 forced 0,1,2,5,6,8,9,7,3,4~
unsigned char LoptRegionConstRequiresReg(Tuple *t)
{
    if (t->kind == 7)
        return 0;
    if (t->kind == 3 && (t->sym->kind == 7 || t->sym->kind == 8))
        return 0;
    if (t->kind == 2 && t->sym->field_3a_1 && !t->sym->field_3a_2)
        return 0;
    return 1;
}
