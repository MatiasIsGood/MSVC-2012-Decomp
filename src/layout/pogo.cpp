// Pogo live-data marking and thread layout.
#include "layout.h"

// @ 0x10213160 open other: the instrumentation-count and symbol walk does not match yet
void LayoutSetPogoLiveData(tagFUNC *f)
{
    if (PogoDataLayout)
        return;
    (void)f;
}

// @ 0x102132a0 open other: qsort and segment linking do not match yet
int LayoutThreadLayoutNodes(tagCALLGRAPHNODE **nodes)
{
    (void)nodes;
    return 0;
}
