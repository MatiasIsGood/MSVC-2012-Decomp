// @ 0x10198560 open 86% layout: the profiled cold block is inline in this build and prove_layout cannot read the order ("not a layout function in this build"); the parent/insert tail also differs in registers and spills
// Restores the wrap region after a block that kills registers: closes the
// current region at the block's terminating location and opens the next one.
// build: /Ob1
#include "unwind.h"

struct tagFUNC {
    char field_0[0xbc];
    tagWRAPLST *regions;
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    void *incoming;
    void *outgoing;
    char field_10[12];
    Tuple *first;
    Tuple *last;
    long generated;
    long killed;
    long liveIn;
    long liveOut;
};

int UWShouldEmitEpilogUnwind();
tagFUNCLOC *UWGetTerminatingFuncLoc(Tuple *);
tagWRAPRGN *UWFindWrapParentRegion(tagWRAPRGN *, long);
tagWRAPRGN *UWCreateWrapRegionDelta(tagWRAPRGN *, long, tagFUNCLOC *, long);
tagWRAPRGN *UWCreateNewWrapRegion(tagWRAPRGN *, tagFUNCLOC *, long, int);
Tuple *UWGetNextNormalTuple(Tuple *);

tagWRAPRGN *UWShrinkWrapRestore(tagFUNC *func, tagBLOCK *block, tagWRAPRGN *region)
{
    Tuple *t = block->last;
    if (UWShouldEmitEpilogUnwind()) {
        tagBLOCK *next = block->next;
        if (next) {
            Tuple *instr = Tuple::FindNextInstrBB(next->first);
            if (instr && instr->kind == 0xf && !Tuple::FindNextInstrBB(instr))
                t = next->last;
        }
    }
    tagFUNCLOC *end = UWGetTerminatingFuncLoc(t);
    region->end = end;
    if (!region->parent && region->mask)
        region = func->regions->region;
    region = UWFindWrapParentRegion(region->parent, block->liveOut);
    if (region->mask != block->liveOut) {
        long added = ~region->mask & block->liveOut;
        if (UWGetNextNormalTuple(end->tuple))
            return UWCreateWrapRegionDelta(region, added, end + 1, block->liveOut);
        return 0;
    }
    if (UWGetNextNormalTuple(end->tuple))
        return UWCreateNewWrapRegion(region, end + 1, block->liveOut, 1);
    return 0;
}
