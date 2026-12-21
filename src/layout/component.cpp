// Adding nodes and weighted edges to the block-layout call graph.
#include "layout.h"

// @ 0x10213490 exact
tagLOGEDGE *LogMakeEdge(tagLOGNODE *from, tagLOGNODE *to, __int64 weight)
{
    tagLOGEDGE *e = (tagLOGEDGE *)GrAddEdge((tagGRAPH *)g_103fa228, (tagGRAPHNODE *)from, (tagGRAPHNODE *)to);
    g_103fa228->edge_count++;
    e->weight = weight;
    return e;
}

// @ 0x102134c0 exact
void LogSubComponentEdge(tagLOGNODE *from, tagLOGNODE *to, __int64 weight)
{
    tagLOGEDGE *e = (tagLOGEDGE *)GrFindEdge((tagGRAPHNODE *)from, (tagGRAPHNODE *)to);
    if (e) {
        if (e->weight > weight)
            e->weight -= weight;
        else
            e->weight = 0;
    }
}

// @ 0x10213460 exact
tagLOGNODE *LogGetComponent(tagCALLGRAPHNODE *cg)
{
    tagLOGNODE *n = cg->field_24;
    if (!n) {
        n = (tagLOGNODE *)GrAddNode((tagGRAPH *)g_103fa228);
        n->sym = cg->field_4;
        n->component = n;
        n->field_28 = n;
        cg->field_24 = n;
        g_103fa228->node_count++;
    }
    return n;
}
