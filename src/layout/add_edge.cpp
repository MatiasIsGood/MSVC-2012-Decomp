// build: ltcg
#include "layout.h"

struct tagGRAPHEDGE {
    tagGRAPHEDGE *nextOut, *nextIn;
    tagGRAPHNODE *source, *sink;
};
struct tagGRAPHNODE {
    tagGRAPHNODE *next, *prev;
    tagGRAPHEDGE *incoming, *outgoing;
};

// Keep the lookup visible to the linker: both endpoints survive the call.
__declspec(noinline) tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *source, tagGRAPHNODE *sink)
{
    for (tagGRAPHEDGE *edge = source->outgoing; edge; edge = edge->nextOut)
        if (edge->sink == sink)
            return edge;
    return 0;
}

// @ 0x10213430 forced frame align on
void LogAddComponentEdge(tagLOGNODE *from, tagLOGNODE *to, __int64 weight)
{
    tagLOGEDGE *edge = (tagLOGEDGE *)GrFindEdge((tagGRAPHNODE *)from, (tagGRAPHNODE *)to);
    if (edge)
        edge->weight += weight;
    else
        LogMakeEdge(from, to, weight);
}
