// Whether a tuple can be killed safely: both it and its predecessor must be instructions, both patterns
// must match, and the destination symbols of their dds lists must agree and be nonzero.
#include "fleet/ncolor_s003.h"

struct DdsNode {
    char pad[0x38];
    unsigned field_38;                              // 0x38
};

int NColDdsMatchCommonPattern(Tuple *, Tuple *);
int NColDdsMatchPatternX(Tuple *, Tuple *);

// @ 0x1017af00 forced 0,2,3,4,5,1,8,6,7; frame align pad; cse L17#2 off; reg t183 edx
int NColDdsIsSafeKill(Tuple *a, Tuple *b)
{
    if (!b)
        return 0;
    Tuple *p = b->prev;
    if (!(p->flags & TUPLE_IS_INSTR))
        return 0;
    if (!(b->flags & TUPLE_IS_INSTR))
        return 0;
    if (!NColDdsMatchCommonPattern(p, b))
        return 0;
    if (!NColDdsMatchPatternX(p, a))
        return 0;
    DdsNode *bside = (DdsNode *)*(void **)((char *)b->dst + 0x24);
    DdsNode *aside = (DdsNode *)*(void **)((char *)a->dst + 0x24);
    if (bside->field_38 != aside->field_38)
        return 0;
    return aside->field_38 != 0;
}
