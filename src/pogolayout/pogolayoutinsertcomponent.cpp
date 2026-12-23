// Links a component into the layout list before or after another one and gives the new head.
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

// @ 0x10212840 exact
tagPOGOCOMP *__fastcall PogoLayoutInsertComponent(tagPOGOCOMP *comp, tagPOGOCOMP *at, tagPOGOCOMP *head, int after)
{
    if (!after) {
        if (at && at != head) {
            comp->next = at;
            comp->prev = at->prev;
            at->prev = comp;
            comp->prev->next = comp;
        } else {
            comp->next = head;
            head->prev = comp;
            head = comp;
        }
    } else if (!at->next) {
        at->next = comp;
        comp->prev = at;
    } else {
        comp->prev = at;
        comp->next = at->next;
        at->next = comp;
        comp->next->prev = comp;
    }
    return head;
}
