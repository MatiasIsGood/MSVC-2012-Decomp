struct Appearance {
    Appearance *next;
    unsigned position;
};
struct RegionRange {
    RegionRange *next;
    int field_4;
    unsigned start, end;
};
struct tagNCOLREGION {
    char field_0[0x10];
    RegionRange *ranges;
    Appearance *defs;
    Appearance *uses;
};
struct BlockData {
    char field_0[0x24];
    unsigned start;
    char field_28[0xc];
};
struct Range {
    unsigned start, end;
    char field_8[0xc];
    int field_14;
};
extern __declspec(thread) BlockData *tls_f648;
extern __declspec(thread) unsigned *tls_f650;
extern __declspec(thread) Range *tls_f668;

// @ 0x101b0950 forced 0,1,2,3,4,5,6,7,14,8,9,10,11,13,12; reg region edx; reg __tls_array$1#2 esi; speed off
unsigned NColLastAppearInBlock(tagNCOLREGION *region, unsigned block)
{
    unsigned last = 0;
    for (Appearance *u = region->uses; u; u = u->next) {
        unsigned pos = u->position;
        // The block table pointer is reloaded on each iteration of both walks.
        unsigned b = ((unsigned *volatile &)tls_f650)[pos];
        if (b > block)
            break;
        if (b >= block)
            last = pos;
    }
    for (Appearance *d = region->defs; d; d = d->next) {
        unsigned pos = d->position;
        unsigned b = ((unsigned *volatile &)tls_f650)[pos];
        if (b > block)
            break;
        if (b >= block && pos > last)
            last = pos;
    }
    return last;
}

// @ 0x10190d90 forced 0,1,2,3,23,24,4,5,6,16,17,18,19,20,21,22,7,11,12,8,9,10,13,14,15; reg end edi; reg i edx; reg last#1 edi; speed off
int NColRangesCover(unsigned first, unsigned last, int count, tagNCOLREGION *region)
{
    Range *range = tls_f668;
    int i = 0;
    for (; i < count && range->end < first; ++i, ++range) {
    }
    if (range->start > first)
        return 0;
    for (; i < count && range->end < last; ++i, ++range) {
        unsigned end = range->end;
        if (tls_f648[tls_f650[end] + 1].start - 1 > end) {
            RegionRange *r = region->ranges;
            while (r) {
                if (r->start > end) {
                    r = 0;
                    break;
                }
                if (r->end == end)
                    break;
                r = r->next;
            }
            if (!r)
                return 0;
        } else if (range->field_14)
            return 0;
    }
    if (i == count || range->start > last)
        return 0;
    return 1;
}
