// Moves a component down its list, which is sorted by weight, and returns the list's new tail.
struct tagCOMPARC {
    int field_0[2];
    __int64 weight;
};
struct tagPOGOCOMP {
    int field_0[3];
    tagCOMPARC *arcs;
    tagPOGOCOMP *prev;
    tagPOGOCOMP *next;
};
// The weight of the component's heaviest arc.
static __forceinline __int64 Weight(const tagPOGOCOMP *comp)
{
    return comp->arcs ? comp->arcs->weight : 0;
}
// @ 0x10212b60 exact
tagPOGOCOMP *PogoLayoutResortComp(tagPOGOCOMP *comp, tagPOGOCOMP *tail)
{
    __int64 weight = Weight(comp);
    tagPOGOCOMP *p = comp->next;
    while (p && weight > Weight(p))
        p = p->next;
    if (p != comp->next) {
        comp->next->prev = comp->prev;
        if (comp->prev)
            comp->prev->next = comp->next;
        if (!p) {
            comp->next = 0;
            comp->prev = tail;
            tail->next = comp;
            tail = comp;
        } else {
            comp->prev = p->prev;
            if (p->prev)
                p->prev->next = comp;
            comp->next = p;
            p->prev = comp;
        }
    }
    return tail;
}
