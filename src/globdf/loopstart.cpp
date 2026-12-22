// globdf.obj: finding the start block of a loop.
#include "flowblocks.h"

tagBLOCK *FgFindBackArcDest(tagBLOCK *block);

static inline unsigned char FgHasBackArc(tagBLOCK *block)
{
    for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut)
        if (arc->destination->number <= block->number)
            return 1;
    return 0;
}

// The first block of the loop that `last` closes. A block in between can close another loop that starts earlier.
// @ 0x1018a190 forced 0,3,4,5,8,9,1,2,6,7,10
tagBLOCK *GdfFindStartOfLoop(tagBLOCK *last)
{
    tagBLOCK *start = FgFindBackArcDest(last);
    for (tagBLOCK *block = last; block != start; block = block->prev) {
        if (FgHasBackArc(block)) {
            tagBLOCK *dest = FgFindBackArcDest(block);
            if (dest->number < start->number)
                start = dest;
        }
    }
    return start;
}
