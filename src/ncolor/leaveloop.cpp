// Find the enclosing loop zone, then leave nested zones through this loop.
struct tagLOOP;
struct tagBLOCK {
    char pad_0[0xac];
    tagLOOP *loop;
    char pad_b0[8];
    int number;
};
struct tagLOOP {
    char pad_0[0x14];
    tagBLOCK *last;
    tagBLOCK *first;
};
struct tagHOTZONE {
    tagHOTZONE *parent;
    char pad_4[0xc];
    tagBLOCK *first;
};

tagHOTZONE *NColLeaveHotZone(tagHOTZONE *, tagBLOCK *, unsigned);

static __forceinline bool StartsLoop(tagBLOCK *b)
{
    return b->loop && b->loop->first == b;
}
static __forceinline bool InLoop(tagHOTZONE *zone, tagBLOCK *b)
{
    return StartsLoop(zone->first) && zone->first->loop == b->loop;
}

// @ 0x101a0470 open 97% regalloc: the parent walk uses eax instead of esi. The original moves its parent step and loop exit to the cold tail
tagHOTZONE *NColLeaveLoopZone(tagHOTZONE *zone, tagBLOCK *block)
{
    tagHOTZONE *outer = zone;
    while (!StartsLoop(outer->first))
        outer = outer->parent;
    if (block->number > outer->first->loop->last->number)
        return outer;

    while (!InLoop(zone, block))
        zone = NColLeaveHotZone(zone, block, 0);
    while (zone && InLoop(zone, block))
        zone = NColLeaveHotZone(zone, block, 0);
    return zone;
}
