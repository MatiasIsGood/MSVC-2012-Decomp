// Restores the registers a block killed: finds the wrap region covering the
// live registers and extends or splits it at the block's terminating location.
// build: /Ob1
#include "unwind.h"

struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    void *incoming;
    void *outgoing;
    char field_10[12];
    Tuple *first;       // 0x1c
    Tuple *last;        // 0x20
    long generated;     // 0x24
    long killed;        // 0x28
    long liveIn;        // 0x2c
    long liveOut;       // 0x30
};
struct tagFUNC {
    char field_0[0xbc];
    tagWRAPLST *regions;
};

int UWShouldEmitEpilogUnwind();
tagFUNCLOC *UWGetTerminatingFuncLoc(Tuple *);
tagWRAPRGN *UWFindWrapParentRegion(tagWRAPRGN *, long);
Tuple *UWGetNextNormalTuple(Tuple *);
tagWRAPRGN *UWCreateNewWrapRegion(tagWRAPRGN *, tagFUNCLOC *, long, int);
tagWRAPRGN *UWCreateWrapRegionDelta(tagWRAPRGN *, long, tagFUNCLOC *, long);

// @ 0x10198560 open 97% regalloc: the profiled original keeps liveOut in ebx and spills func; ours spills liveOut
tagWRAPRGN *__fastcall UWShrinkWrapRestore(tagFUNC *func, tagBLOCK *block, tagWRAPRGN *region)
{
    long mask = block->liveOut;
    Tuple *t;
    if (UWShouldEmitEpilogUnwind()) {
        tagBLOCK *next = block->next;
        if (next) {
            Tuple *u = Tuple::FindNextInstrBB(next->first);
            if (u && u->kind == 0xf && !Tuple::FindNextInstrBB(u))
                t = next->last;
            else
                t = block->last;
        } else
            t = block->last;
    } else
        t = block->last;
    tagFUNCLOC *end = UWGetTerminatingFuncLoc(t);
    region->end = end;
    if (region->parent)
        region = UWFindWrapParentRegion(region->parent, mask);
    else if (region->mask)
        region = func->regions->region;
    if (region->mask != mask) {
        long added = ~region->mask & mask;
        if (UWGetNextNormalTuple(end->tuple))
            return UWCreateWrapRegionDelta(region, added, end + 1, mask);
        return 0;
    }
    if (UWGetNextNormalTuple(end->tuple))
        return UWCreateNewWrapRegion(region, end + 1, mask, 1);
    return 0;
}
