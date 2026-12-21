// Subtract sorted, inclusive ranges from a list of tuple regions. Keep a range
// at the cursor until its end has been passed: it may cover several regions.
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    int field_4;
    unsigned start;
    unsigned end;
};

struct tagNCOLRANGE {
    unsigned start;
    unsigned end;
    char pad[0xc];
    int field_14;
};

// @ 0x100c8860 open 82% regalloc: range cursor and output index spill differently
int NColSubtractRangesFromTupRegions(tagNCOLRANGE *ranges, int count,
                                    tagNCOLTUPRGN *region, tagNCOLRANGE *out)
{
    int used = 0;
    int i = 0;
    for (; region; region = region->next) {
        unsigned start = region->start;
        unsigned end = region->end;
        unsigned lo, hi;

        for (; i < count; ++i) {
            lo = ranges[i].start;
            hi = ranges[i].end;
            if (lo > end || start <= hi || lo >= start)
                break;
        }
        while (i < count && lo <= end) {
            if (lo > start) {
                out[used].start = start;
                out[used].end = lo - 1;
                out[used].field_14 = 0;
                ++used;
            }
            if (hi >= end)
                break;
            start = hi + 1;
            if (++i == count)
                break;
            lo = ranges[i].start;
            hi = ranges[i].end;
        }
        if (i >= count || lo > end) {
            out[used].start = start;
            out[used].end = end;
            out[used].field_14 = 0;
            ++used;
        }
    }
    return used;
}
