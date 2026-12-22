// Widen an allocation window inside a gap, stopping at splits and loop boundaries.
struct tagBLOCK;
struct tagHOTZONE {
    tagHOTZONE *parent;
    char pad_4[8];
    tagBLOCK *first, *last;
};
struct Arc {
    Arc *nextOut, *nextIn;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    char pad_0[8];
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
unsigned char FgHasBackArc(tagBLOCK *);
int NColBlDominatesBl(unsigned, unsigned);
int NColBlPostDominatesBl(unsigned, unsigned);

// @ 0x100c6a40 open 87% regalloc: the original keeps the block map in edx and the block list in esi at entry. This build retains the map in edi and the list in edx and lays out the two scans differently.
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
        if (blockOf[gapStart] >= a || limit <= b)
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
        do {
            if (blocks[j]->zone == zone) {
                if (NColBlPostDominatesBl(j, hi)) {
                    if (NColBlDominatesBl(hi, j))
                        break;
                } else if (FgHasBackArc(blocks[j])) {
                    j = limit + 1;
                    break;
                }
            }
        } while (++j <= blockOf[gapEnd]);
        if (j > limit)
            break;
        hi = j;
    }

    unsigned lo = blockOf[begin];
    while (lo > blockOf[gapStart]) {
        Arc *arc = blocks[lo]->preds;
        while (arc && !arc->from->succs->nextOut)
            arc = arc->nextIn;
        if (arc)
            break;
        unsigned j;
        // The unsigned search assumes a positive lower block or a reachable dominator.
        for (j = lo - 1; j >= blockOf[gapStart]; --j) {
            if (NColBlDominatesBl(j, lo) && NColBlPostDominatesBl(lo, j))
                break;
        }
        if (j < blockOf[gapStart])
            break;
        lo = j;
    }

    unsigned finalFirst = lo == blockOf[gapStart] ? gapStart : tls_0.data[lo].start;
    unsigned finalLast = hi == limit ? gapEnd : tls_0.data[hi + 1].start - 1;
    *first = finalFirst;
    *last = finalLast;
}
