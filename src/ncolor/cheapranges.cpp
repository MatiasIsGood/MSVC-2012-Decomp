struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLRANGE {
    char pad_0[8];
    unsigned start, end;
    unsigned count;
    int field_14;
};
char *getmem(unsigned, unsigned);

// @ 0x100c9200 open 94% regalloc: the signed loop matches the nonpositive-count exit, but the build advances the address of count in eax and saves ebx late
tagNCOLTUPRGN *NColCheapRangesToMinTupleRegions(tagNCOLRANGE *ranges, int n, int one)
{
    if (one) {
        unsigned count = 0;
        tagNCOLRANGE *best = 0;
        if (n > 0) {
            do {
                if (ranges->count > count) {
                    count = ranges->count;
                    best = ranges;
                }
                ++ranges;
            } while (--n);
        }
        if (!best)
            return 0;
        tagNCOLTUPRGN *r = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
        r->start = best->start;
        r->end = best->end;
        return r;
    }

    tagNCOLTUPRGN *head = 0;
    for (int i = n - 1; i >= 0; --i) {
        if (!ranges[i].count)
            continue;
        tagNCOLTUPRGN *r = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
        r->start = ranges[i].start;
        r->end = ranges[i].end;
        if (head) {
            head->prev = r;
            r->next = head;
        }
        head = r;
    }
    return head;
}
