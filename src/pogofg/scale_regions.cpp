// build: ltcg
// The regions between two pragmas whose counts are scaled: finding them, and giving them the counts around them.
#include "flow_counts.h"

__declspec(thread) ThreadBlock tls_0;
void PogoFgPropagateCountsRegion(tagFLOWGRAPH *, tagBLOCK *, tagBLOCK *, int);
void PogoFgGenCountsRegion(tagBLOCK *, tagBLOCK *, __int64);
void PogoFgConnectScaleBlock(tagFUNC *, tagBLOCK *, tagBLOCK *);
void PogoFgScaleRegion(tagFUNC *, tagBLOCK *, tagBLOCK *);

// Marked in another file; the linker needs to see here which registers it leaves alone.
__declspec(noinline) tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to)
{
    for (tagARC *arc = ((tagBLOCK *)from)->succs; arc; arc = arc->nextSucc)
        if (arc->to == (tagBLOCK *)to)
            return (tagGRAPHEDGE *)arc;
    return 0;
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// Cuts the region that `start` opens at the end of `block` out of the graph and puts it into the list of regions.
// Returns the block that took its place.
// @ 0x1020cef0 forced frame align on; reg t362 eax; order 9 6 < 8; order 9 7 < 8
tagBLOCK *PogoFgGetScaleRegion(tagFUNC *func, tagBLOCK *block, Tuple *start, int wantFirst)
{
    int number = block->number;
    if (tls_0.state.regionEnds[number + 1])
        return block->next;
    ScaleRegion *region = (ScaleRegion *)getmem(8, sizeof(ScaleRegion));
    region->next = tls_0.state.regions;
    region->first = block->next;
    tls_0.state.regions = region;
    tls_0.state.regionEnds[number + 1] = 1;
    DeleteArc(func, block->succs);
    for (;;) {
        block = block->next;
        Tuple *t = Tuple::FindNextInstrBB(block->first);
        if (t && IsProbe(t, PROBE_REGION_END)) {
            if (t->probe->id == start->probe->id)
                break;
            Tuple::Remove(t);
        }
        for (;;) {
            Tuple *last = block->last->prev;
            if (!IsProbe(last, PROBE_REGION_START))
                break;
            if (tls_0.state.keepRegions) {
                Tuple::Remove(last);
                break;
            }
            block = PogoFgGetScaleRegion(func, block, last, 0);
        }
    }
    tls_0.state.regionEnds[block->number] = 1;
    region->last = block->prev;
    DeleteArc(func, block->preds);
    if (wantFirst)
        block = region->first;
    return block;
}

static __forceinline bool HasCountedSucc(tagBLOCK *block)
{
    for (tagARC *arc = block->succs; arc; arc = arc->nextSucc)
        if (!(arc->flags & ARC_IGNORED))
            return true;
    return false;
}

// Scales the counts of all regions, then ties each region into the graph again with the counts of its ends.
// @ 0x1020e4b0 forced frame align on
void PogoFgScaleCountsPropagation(tagFUNC *func)
{
    ScaleRegion *done = 0;
    for (ScaleRegion *rest = tls_0.state.regions; rest;) {
        ScaleRegion *region = rest;
        tagBLOCK *before = region->first->prev;
        tagBLOCK *after = region->last->next;
        DeleteArc(func, FindArc(before, after));
        PogoFgScaleRegion(func, before, after);
        rest = rest->next;
        region->next = done;
        done = region;
    }
    for (; done; done = done->next) {
        tagBLOCK *before = done->first->prev;
        tagBLOCK *after = done->last->next;
        tagARC *arc = FgAddArc(func, before, done->first);
        arc->count = before->count;
        arc->counted = 1;
        if (HasCountedSucc(done->last)) {
            tagPROBEINFO *probe = done->last->last->prev->probe;
            tagARC *out = FgAddArc(func, done->last, after);
            out->count = probe->notTaken;
            out->counted = 1;
        } else {
            tagARC *out = FgAddArc(func, done->last, after);
            out->count = after->count;
            out->counted = 1;
        }
    }
    tls_0.state.probabilities = 1;
}

// The same for counts that are probabilities: each region starts from the count of the block before it.
// @ 0x1020e320 forced conv ?PogoFgPropagateCountsRegion@@YIXPAUtagFLOWGRAPH@@PAUtagBLOCK@@1H@Z dead=0; frame align on; reg t384 eax
void PogoFgScaleCountsProbability(tagFUNC *func)
{
    for (ScaleRegion *region = tls_0.state.regions; region; region = region->next) {
        tagBLOCK *before = region->first->prev;
        __assume(before != 0);
        DeleteArc(func, FindArc(before, region->last->next));
    }
    tagBLOCK *previousEnd = 0;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        if (!tls_0.state.regionEnds[block->number])
            continue;
        tagBLOCK *start = block;
        Tuple *open = block->first->prev;
        if (previousEnd) {
            if (block->number == previousEnd->number + 3) {
                PogoFgPropagateCountsRegion(func->graph, previousEnd, block, 1);
            } else if (!previousEnd->next->counted) {
                tagARC *arc = FindArc(previousEnd, previousEnd->next);
                previousEnd->next->counted = 1;
                previousEnd->next->count = arc->count;
                tagARC *out = previousEnd->next->succs;
                out->counted = 1;
                out->count = arc->count;
            }
        }
        tagBLOCK *end = block;
        Tuple *close;
        while (close = end->first->next, !IsProbe(close, PROBE_REGION_END))
            end = end->next;
        Tuple::Remove(open);
        Tuple::Remove(close);
        tls_0.state.regionEnds[block->number] = 0;
        tls_0.state.regionEnds[end->number] = 0;
        block = block->prev;
        end = end->prev;
        PogoFgConnectScaleBlock(func, block, start);
        PogoFgConnectScaleBlock(func, end, end->next);
        PogoFgGenCountsRegion(block->next, end, block->count);
        previousEnd = end;
    }
}

// Not marked: the arguments are not the same everywhere.
tagBLOCK *CutScaleRegion(tagFUNC *func, tagBLOCK *block, Tuple *start)
{
    return PogoFgGetScaleRegion(func, block, start, 1);
}
