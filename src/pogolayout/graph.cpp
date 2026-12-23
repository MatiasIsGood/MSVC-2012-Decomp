// build: ltcg
// The component graph: arcs link components and are kept ordered by weight.
#include "pogolayout.h"

// The two halves of an arc's weight as the one number they are.
static __forceinline __int64 Weight(const tagCOMPARC *arc)
{
    return *(const __int64 *)&arc->weight_lo;
}

// Insert an arc into the weight-ordered list of one of its components.
// @ 0x102127c0 open frame: the original spills `which` to [ebp-4] and keeps it in edi; the build keeps it in ebx
void __fastcall PogoLayoutInsertArcForComp(tagCOMPARC *arc, CARC_ENUM which)
{
    tagPOGOCOMP *anchor = arc->comp[which];
    tagCOMPARC *p = anchor->arcs;
    tagCOMPARC *prev = 0;
    while (p) {
        if (p->weight_hi < arc->weight_hi)
            break;
        if (p->weight_hi == arc->weight_hi && p->weight_lo <= arc->weight_lo)
            break;
        prev = p;
        p = (p->comp[0] == anchor) ? p->next[0] : p->next[1];
    }
    arc->next[which] = p;
    arc->prev[which] = prev;
    if (p) {
        if (p->comp[0] == anchor)
            p->prev[0] = arc;
        else
            p->prev[1] = arc;
    }
    if (!prev)
        anchor->arcs = arc;
    else {
        if (prev->comp[0] == anchor)
            prev->next[0] = arc;
        else
            prev->next[1] = arc;
    }
}

// @ 0x10212c90 exact
void __fastcall PogoLayoutUnlinkArcFromComp(tagCOMPARC *arc, CARC_ENUM which)
{
    tagPOGOCOMP *comp0 = arc->comp[0];
    tagCOMPARC *next = arc->next[which];
    tagCOMPARC *prev = arc->prev[which];
    tagPOGOCOMP *comp1 = arc->comp[1];
    arc->next[which] = 0;
    arc->prev[which] = 0;
    if (prev) {
        if (prev->comp[0] == comp0 || prev->comp[0] == comp1)
            prev->next[0] = next;
        else
            prev->next[1] = next;
    } else {
        if (which == CARC_FIRST)
            comp0->arcs = next;
        else
            comp1->arcs = next;
    }
    if (next) {
        if (next->comp[0] == comp0 || next->comp[0] == comp1)
            next->prev[0] = prev;
        else
            next->prev[1] = prev;
    }
}

// @ 0x102127b0 exact
void __fastcall PogoLayoutInsertArc(tagCOMPARC *arc)
{
    PogoLayoutInsertArcForComp(arc, CARC_FIRST);
    PogoLayoutInsertArcForComp(arc, CARC_SECOND);
}

// @ 0x10212c80 exact
void __fastcall PogoLayoutUnlinkArc(tagCOMPARC *arc)
{
    PogoLayoutUnlinkArcFromComp(arc, CARC_FIRST);
    PogoLayoutUnlinkArcFromComp(arc, CARC_SECOND);
}
// @ 0x10212c10 exact
void __fastcall PogoLayoutSubComponentArc(tagPOGOCOMP *comp, tagPOGOCOMP *other, __int64 amount)
{
    tagCOMPARC *a = comp->arcs;
    while (a) {
        if (a->comp[0] == comp) {
            if (a->comp[1] == other)
                break;
            a = a->next[0];
        } else {
            if (a->comp[0] == other)
                break;
            a = a->next[1];
        }
    }
    if (!a)
        return;
    __int64 weight = *(__int64 *)&a->weight_lo;
    if (weight >= amount) {
        weight -= amount;
        a->weight_lo = (int)weight;
        a->weight_hi = *((int *)&weight + 1);
    } else {
        a->weight_lo = 0;
        a->weight_hi = 0;
    }
    PogoLayoutUnlinkArc(a);
    if ((a->weight_lo | a->weight_hi) == 0)
        PogoLayoutFreeArc(a);
    else
        PogoLayoutInsertArc(a);
}

// Add `amount` to the weight of the arc between two components, allocating it if absent.
// @ 0x10212120 forced frame align on
void __fastcall PogoLayoutAddComponentArc(tagPOGOCOMP *comp, tagPOGOCOMP *other, __int64 amount)
{
    tagCOMPARC *a = comp->arcs;
    while (a) {
        if (a->comp[0] == comp) {
            if (a->comp[1] == other)
                break;
            a = a->next[0];
        } else {
            if (a->comp[0] == other)
                break;
            a = a->next[1];
        }
    }
    if (a) {
        *(__int64 *)&a->weight_lo += amount;
        PogoLayoutUnlinkArc(a);
    } else {
        a = PogoLayoutAllocArc(comp, other, amount);
    }
    PogoLayoutInsertArc(a);
}
