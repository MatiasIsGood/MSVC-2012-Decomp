// Links an arc into one end component's arc list, ordered by weight.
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

enum CARC_ENUM { CARC_SRC, CARC_DST };
// @ 0x102127c0 forced 0,2,1,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22
void __fastcall PogoLayoutInsertArcForComp(tagCOMPARC *arc, CARC_ENUM end)
{
    tagPOGOCOMP *comp = end ? arc->ends[1] : arc->ends[0];
    tagCOMPARC *prev = 0;
    tagCOMPARC *e = comp->arcs;
    while (e && e->weight > arc->weight) {
        prev = e;
        e = e->ends[0] == comp ? e->next[0] : e->next[1];
    }
    arc->next[end] = e;
    arc->prev[end] = prev;
    if (e) {
        if (e->ends[0] == comp)
            e->prev[0] = arc;
        else
            e->prev[1] = arc;
    }
    if (prev) {
        if (prev->ends[0] == comp)
            prev->next[0] = arc;
        else
            prev->next[1] = arc;
    } else
        comp->arcs = arc;
}
