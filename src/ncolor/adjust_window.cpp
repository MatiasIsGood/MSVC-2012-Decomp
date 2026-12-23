// build: ltcg
// Widen an allocation window inside a gap, stopping at splits and loop boundaries.
struct tagBLOCK;
struct ZoneExit;
struct tagHOTZONE {
    tagHOTZONE *parent;
    char pad_4[8];
    tagBLOCK *first, *last;                     // 0xc, 0x10
    ZoneExit *exits;                            // 0x14
    char pad_18[8];
    int field_20;                               // 0x20
};
struct ZoneLink {
    char pad_0[0xc];
    tagHOTZONE *zone;
};
struct ZoneExit {
    ZoneLink *link;
    ZoneExit *next;
};
struct Arc {
    Arc *nextOut, *nextIn;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[4];
    Arc *preds, *succs;
    char pad_10[0xb4 - 0x10];
    tagHOTZONE *zone;
    unsigned cluster;
};
struct BlockData {
    char pad_0[0x24];
    unsigned start;
    char pad_28[0xc];
};
struct AllocatorTls {
    char pad_0[0xf648];
    BlockData *data;
    tagBLOCK **blocks;
    unsigned *blockOf;
};
__declspec(thread) AllocatorTls tls_0;
int NColZoneIsProblematic(tagHOTZONE *);
int NColHotZoneIsParent(tagHOTZONE *, tagHOTZONE *);
unsigned char FgHasBackArc(tagBLOCK *);
int NColBlDominatesBl(unsigned, unsigned);
int NColBlPostDominatesBl(unsigned, unsigned);

// The assumption keeps each use a load of its own, as in the original.
static __forceinline unsigned BlockOf(unsigned *blockOf, unsigned position)
{
    unsigned *entry = &blockOf[position];
    __assume(entry != 0);
    return *entry;
}

// The following choices leave 10 bytes different in 659. At +0x7c the original reloads end
// into ebx before the branch. Our second zone test jumps back to that reload instead.
// layout 0,1,19,20,21,39,2,3~,22,23,24,25,5,6,4,7,8,9,10,11,33,34,13,14,15,16,26,18,35,36,37,38,40,41,42,17,27,28,29,30,49,48,52,50,51,12,31,43,44,45,46,47,53,54,55,63,57,58,56,59,60,61,62,32,64
// speed off; counts entry=1000 fill; prio _end$1 last; reg t667#1 eax
// prio _blocks$1 41; prio _blockOf$1 40; prio _finalFirst$1 41; order 0 21 < 18
// @ 0x100c6a40 open 90% regalloc: the reload of end in the zone loop follows the first branch
void NColAdjustWindow(unsigned *first, unsigned *last, unsigned gapStart, unsigned gapEnd)
{
    unsigned end = *last;
    unsigned begin = *first;
    unsigned *blockOf = tls_0.blockOf;
    tagBLOCK **blocks = tls_0.blocks;
    unsigned limit = blockOf[gapEnd];

    for (tagHOTZONE *zone = blocks[blockOf[begin]]->zone; zone; zone = zone->parent) {
        if (NColZoneIsProblematic(zone))
            break;
        unsigned a = zone->first->cluster;
        unsigned b = zone->last->cluster;
        if (BlockOf(blockOf, gapStart) >= a || limit <= b)
            break;
        begin = tls_0.data[a].start - 1;
        end = tls_0.data[b + 1].start;
    }

    unsigned hi = blockOf[end];
    while (hi < limit) {
        tagBLOCK *block = blocks[hi];
        Arc *arc = block->succs;
        while (arc && !arc->to->preds->nextIn)
            arc = arc->nextOut;
        if (arc || FgHasBackArc(block))
            break;
        tagHOTZONE *zone = block->zone;
        if (zone && !NColBlPostDominatesBl(zone->last->cluster, hi))
            break;
        unsigned j = hi + 1;
        if (j > limit)
            break;
        tagBLOCK **next = &blocks[j];
        do {
            if ((*next)->zone == zone) {
                if (NColBlPostDominatesBl(j, hi)) {
                    if (NColBlDominatesBl(hi, j))
                        break;
                } else if (FgHasBackArc(*next)) {
                    j = limit + 1;
                    break;
                }
            }
            j++;
            next++;
        } while (j <= blockOf[gapEnd]);
        if (j > limit)
            break;
        hi = j;
    }

    unsigned lo = blockOf[begin];
    while (lo > BlockOf(blockOf, gapStart)) {
        Arc *arc = blocks[lo]->preds;
        while (arc && !arc->from->succs->nextOut)
            arc = arc->nextIn;
        if (arc)
            break;
        // The unsigned search assumes a positive lower block or a reachable dominator.
        unsigned j = lo - 1;
        if (j < BlockOf(blockOf, gapStart))
            break;
        do {
            if (NColBlDominatesBl(j, lo) && NColBlPostDominatesBl(lo, j))
                break;
        } while (--j >= BlockOf(blockOf, gapStart));
        if (j < BlockOf(blockOf, gapStart))
            break;
        lo = j;
    }

    unsigned finalFirst = lo == BlockOf(blockOf, gapStart) ? gapStart : tls_0.data[lo].start;
    unsigned finalLast = hi == limit ? gapEnd : tls_0.data[hi + 1].start - 1;
    *first = finalFirst;
    *last = finalLast;
}

// The bodies let the link see that both calls leave ecx alone.
__declspec(noinline) int NColZoneIsProblematic(tagHOTZONE *zone)
{
    if (zone->field_20)
        return 1;
    ZoneExit *exit = zone->exits;
    if (!exit)
        return 1;
    tagBLOCK *after = zone->last->next;
    while (exit) {
        for (tagHOTZONE *z = exit->link->zone; z; z = z->parent) {
            if (z->first != after && !NColHotZoneIsParent(zone, z->first->zone))
                return 1;
        }
        exit = exit->next;
    }
    return 0;
}

__declspec(noinline) int NColHotZoneIsParent(tagHOTZONE *zone, tagHOTZONE *inner)
{
    for (; inner; inner = inner->parent)
        if (zone == inner)
            return 1;
    return 0;
}
