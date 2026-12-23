// Reorder a component within the list by weight, and reinsert merged components.
#include "pogolayout.h"

tagPOGOCOMP *__fastcall PogoLayoutInsertComponent(tagPOGOCOMP *comp, tagPOGOCOMP *place, tagPOGOCOMP *head, int behind);

// @ 0x10212b60 open regalloc: the original walks the list in ebx/edx; the build uses different live ranges
tagPOGOCOMP *__fastcall PogoLayoutResortComp(tagPOGOCOMP *root, tagPOGOCOMP *comp)
{
    tagCOMPARC *arc = root->arcs;
    int cur_hi, cur_lo;
    if (arc) {
        cur_lo = arc->weight_lo;
        cur_hi = arc->weight_hi;
    } else {
        cur_lo = 0;
        cur_hi = 0;
    }
    int hi = cur_hi, lo = cur_lo;
    tagPOGOCOMP *p = comp->next;
    tagPOGOCOMP *prev = 0;
    while (p) {
        tagCOMPARC *a = p->arcs;
        int phi = a ? a->weight_lo : 0, plo = a ? a->weight_hi : 0;
        if (hi > phi || (hi == phi && (unsigned)lo >= (unsigned)plo))
            break;
        prev = p;
        p = p->next;
    }
    if (p == comp)
        return comp;
    if (prev == comp) {
        comp->prev = root->prev;
        tagPOGOCOMP *x = root->prev;
        root->prev = comp;
        if (x)
            x->next = comp;
        comp->next = root;
    } else if (!p) {
        comp->next = p;
        if (prev)
            prev->next = comp;
        comp->prev = prev;
    } else {
        comp->prev = p->prev;
        comp->next = p;
        if (p->prev)
            p->prev->next = comp;
        p->prev = comp;
    }
    return comp;
}

static __forceinline __int64 WeightOf(tagPOGOCOMP *comp)
{
    return comp->arcs ? *(__int64 *)&comp->arcs->weight_lo : 0;
}

// Puts a component back into the list, which is sorted by the weight of each component's first arc.
// @ 0x10212af0 open regalloc: the original keeps the two weights in esi/edi; the build's live ranges differ
tagPOGOCOMP *__fastcall PogoLayoutReinsert(tagPOGOCOMP *head, tagPOGOCOMP *comp)
{
    tagPOGOCOMP *first = head;
    tagCOMPARC *a = first->arcs;
    int hi, lo;
    if (a) {
        lo = a->weight_lo;
        hi = a->weight_hi;
    } else {
        hi = 0;
        lo = 0;
    }
    tagPOGOCOMP *p = comp;
    tagCOMPARC *pa = p->arcs;
    int phi = pa ? pa->weight_lo : 0, plo = pa ? pa->weight_hi : 0;
    int phi2 = pa ? pa->weight_hi : 0;
    tagPOGOCOMP *next = p->prev;
    if (hi > phi || (hi == phi && (unsigned)lo >= (unsigned)plo)) {
        return PogoLayoutInsertComponent(first, p, comp, 1);
    }
    return PogoLayoutInsertComponent(first, p, comp, 0);
}
