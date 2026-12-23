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
