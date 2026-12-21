// build: ltcg
// Virtual-to-physical line translation (vlines.obj): linked with LinVirtualToLineRange so LTCG keeps ecx across the call.
#include "vlines.h"

// Real LinVirtualToLineRange body (src/vlines/ranges.cpp): reads ecx without modifying it.
__declspec(noinline) tagLINERANGE *__fastcall LinVirtualToLineRange(unsigned long virtualLine)
{
    if (!virtualLine || virtualLine > tls_11548)
        return 0;
    tagLINERANGE *r = tls_11540;
    if (!r)
        r = tls_1153c;
    while (r) {
        if (virtualLine < r->start)
            r = r->prev;
        else if (virtualLine > r->end)
            r = r->next;
        else {
            tls_11540 = r;
            return r;
        }
    }
    return 0;
}

// @ 0x101ee0a0 exact
unsigned long __fastcall LinVirtualToPhysicalLine(unsigned long virtualLine)
{
    tagLINERANGE *range = LinVirtualToLineRange(virtualLine);
    if (!range)
        return 0;
    return range->physical - range->start + virtualLine;
}
