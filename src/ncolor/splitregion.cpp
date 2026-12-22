// Splitting a region's tup ranges at a position.
char *__fastcall getmem(unsigned pool, unsigned size);

// Lists kept backwards: each node is {next, tup number}.
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned num;                                   // 0x4
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                            // 0x0
    tagNCOLTUPRGN *prev;                            // 0x4
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLREGION {
    tagNCOLREGION *field_0;                         // 0x0
    tagNCOLREGION *field_4;                         // 0x4
    void *field_8;                                  // 0x8
    void *field_c;                                  // 0xc
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *field_14;                    // 0x14
    tagNCOLTUPNUMLIST *field_18;                    // 0x18
    int pad[2];                                     // 0x1c..0x23
    unsigned lo;                                    // 0x24
    unsigned hi;                                    // 0x28
};

tagNCOLTUPNUMLIST *NColReverseTupNumList(tagNCOLTUPNUMLIST *);

// @ 0x10222880 open 100% regalloc: 407B exact size, 7 bytes differ at +80: the reload of the spilled &r->end for the first maximum takes edx, not ebx, and so stands after the store to n->start; no reg, prio or unspill line tried moves it
tagNCOLREGION *NColSplitRegion(tagNCOLREGION *a, unsigned pos)
{
    tagNCOLREGION *res = (tagNCOLREGION *)getmem(8, 0x40);
    tagNCOLTUPRGN *tail = 0;
    tagNCOLTUPRGN *r = a->ranges;
    while (r) {
        tagNCOLTUPRGN *next = r->next;
        if (r->end >= pos) {
            if (r->start >= pos) {
                // whole run moves to the new region
                if (!r->prev)
                    a->ranges = next;
                else
                    r->prev->next = next;
                if (next)
                    next->prev = r->prev;
            } else {
                // the run straddles pos: split it
                tagNCOLTUPRGN *n = (tagNCOLTUPRGN *)getmem(8, 0x10);
                n->start = r->start > pos ? r->start : pos;
                unsigned end = r->end;   // in a local: written like start, the reloads below swap eax and ebx
                if (end <= pos)
                    end = pos;
                n->end = end;
                unsigned before = pos - 1;
                r->start = r->start < before ? r->start : before;
                r->end = r->end < before ? r->end : before;
                r = n;
            }
            // append r to the new region's list
            if (!tail) {
                res->ranges = r;
                r->prev = 0;
            } else {
                r->prev = tail;
                tail->next = r;
            }
            r->next = 0;
            tail = r;
        }
        r = next;
    }

    // The field_14 and field_18 lists are kept backwards; reverse, then split.
    tagNCOLTUPNUMLIST *l14 = NColReverseTupNumList(a->field_14);
    a->field_14 = 0;
    tagNCOLTUPNUMLIST *l18 = NColReverseTupNumList(a->field_18);
    a->field_18 = 0;
    a->lo = 0;
    a->hi = 0;
    res->lo = 0;
    res->hi = 0;

    for (tagNCOLTUPNUMLIST *q = l14; q; ) {
        tagNCOLTUPNUMLIST *next = q->next;
        unsigned num = q->num;
        tagNCOLREGION *dst = num >= pos ? res : a;
        q->next = dst->field_14;
        dst->field_14 = q;
        dst->lo = num;
        if (dst->hi == 0)
            dst->hi = num;
        q = next;
    }

    for (tagNCOLTUPNUMLIST *p = l18; p; ) {
        tagNCOLTUPNUMLIST *next = p->next;
        unsigned num = p->num;
        tagNCOLREGION *dst = num >= pos ? res : a;
        p->next = dst->field_18;
        dst->field_18 = p;
        if (dst->lo == 0 || dst->lo > num)
            dst->lo = num;
        if (dst->hi < num)
            dst->hi = num;
        p = next;
    }

    // Link the new region after a in the list.
    res->field_0 = a->field_0;
    a->field_0 = res;
    return res;
}
