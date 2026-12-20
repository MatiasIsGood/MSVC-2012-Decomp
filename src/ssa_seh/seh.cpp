// build: ltcg
// The SEH/SSA passes: detecting try regions and write-through scalars.
#include "ssa_seh.h"
#include "fleet/warn_s075.h"

// The whole-program link sees that this leaves edx alone, so callers keep their second argument in edx
// across the call. This is the real body (rgn.cpp).
__declspec(noinline) int __fastcall RgnIs1DominatedBy2(tagREGION *a, tagREGION *b)
{
    if (!a || !b)
        return 0;
    do {
        if (a == b)
            return 1;
        a = a->parent;
        if (a == b)
            return 1;
    } while (a);
    return 0;
}

// @ 0x101e4ea0 exact
int __fastcall SsaDefIsTryWithExcept(tagREGION *r, tagREGION **out)
{
    for (tagREGIONLIST *p = r->regions; p; p = p->next) {
        if (p->region->kind == 4) {
            *out = p->region;
            return 1;
        }
    }
    return 0;
}

// @ 0x101e4ec0 exact
int __fastcall SsaDefIsTryWithFinally(tagREGION *r, tagREGION **out)
{
    for (tagREGIONLIST *p = r->regions; p; p = p->next) {
        if (p->region->kind == 5) {
            *out = p->region;
            return 1;
        }
    }
    return 0;
}

// @ 0x101e55b0 exact
int __fastcall SsaTryRegionLCA(Tuple *t1, Tuple *unused, Tuple *t2)
{
    tagREGION *r1 = (tagREGION *)t1->prev->block;
    tagREGION *r2 = (tagREGION *)t2->block;
    if (!r1)
        return 0;
    if (r1 == r2)
        return 1;
    if (r2->kind == 3) {
        Tuple *p = Tuple::FindPrev(r2->field_8, 0x19);
        if (p->field_28->field_ac == 0) {
            r2 = r2->parent;
            while (r2) {
                if (r2->kind == 2)
                    break;
                if (r2->kind != 3)
                    break;
                if (r2 == r1)
                    return 1;
                r2 = r2->parent;
            }
        }
    }
    return 0;
}

// @ 0x101e53b0 forced 0,2,3,4,1,5
int __fastcall SsaReachesThroughHandler(tagREGION *a, tagREGION *b, tagREGION *c)
{
    if (RgnFindContainingHandler(b) != c)
        return 1;
    if (RgnIs1DominatedBy2(b, c) && !RgnIs1DominatedBy2(a, c))
        return 1;
    return 0;
}

// @ 0x101e4d40 exact
void __fastcall SsaAccumulate(Tuple *t, tagTUPLELIST **list, int *count)
{
    tagTUPLELIST *p = *list;
    while (p) {
        if (p->tup == t)
            return;
        p = p->next;
    }
    ++*count;
    tagTUPLELIST *node = (tagTUPLELIST *)getmem(0x19, 8);
    tagTUPLELIST *old = *list;
    node->next = 0;
    node->tup = t;
    *list = node;
    if (old)
        node->next = old;
}
