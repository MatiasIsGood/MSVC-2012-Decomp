// Moves a component to its place in the layout list, ordered by the weight of its heaviest arc.
struct tagPOGOCOMP;
struct tagCOMPARC {
    tagPOGOCOMP *ends[2];
    __int64 weight;
    tagCOMPARC *next[2];
    tagCOMPARC *prev[2];
};
struct tagPOGOCOMP {
    int field_0;
    int field_4;
    int field_8;
    tagCOMPARC *arcs;
    tagPOGOCOMP *next;
    tagPOGOCOMP *prev;
};

tagPOGOCOMP *__fastcall PogoLayoutInsertComponent(tagPOGOCOMP *, tagPOGOCOMP *, tagPOGOCOMP *, int);
// @ 0x10212af0 forced prio _comp$1 last
tagPOGOCOMP *__fastcall PogoLayoutReinsert(tagPOGOCOMP *comp, tagPOGOCOMP *head)
{
    __int64 weight = comp->arcs ? comp->arcs->weight : 0;
    int after = 0;
    tagPOGOCOMP *at;
    tagPOGOCOMP *p = head;
    for (;;) {
        at = p;
        __int64 other = p->arcs ? p->arcs->weight : 0;
        p = p->next;
        if (weight >= other)
            break;
        if (!p) {
            after = 1;
            break;
        }
    }
    return PogoLayoutInsertComponent(comp, at, head, after);
}
