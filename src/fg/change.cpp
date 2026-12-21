// Changing an endpoint relinks both adjacency lists. Save the old arc
// information before GrDeleteEdge can put the node on the free list.
#include "tuple.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct tagGRAPH;
struct tagGRAPHEDGE;

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned char field_20;
    int field_24;
};

struct tagLOOP {
    char pad_0[0xc];
    tagBLOCK *header;
    int field_10;
    tagBLOCK *first;
    tagBLOCK *tail;
};

struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char pad_10[0xc];
    Tuple *marker;
    Tuple *last;
    char pad_24[0x88];
    tagLOOP *loop;
    char pad_b0[0xc];
    unsigned char hasProfile;
    char pad_bd[0x13];
    unsigned __int64 nonReturnCount;
};

struct tagFLOWGRAPH {
    char pad_0[0x10];
    int pool;
    int field_14;
    int arcSize;
    int field_1c;
    tagARC *freeArc;
};

struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
};

extern __declspec(thread) int tls_1073c;

char *__fastcall getmem(unsigned int, unsigned int);
void __fastcall GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
void __fastcall FgDeleteBlock(tagFUNC *, tagBLOCK *);
void __fastcall LgUpdateTails(tagLOOP *, tagBLOCK *);
__int64 __fastcall PogoNonReturnCount(Tuple *, Tuple *);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);

// @ 0x10049be0 open 79% regalloc: stack slots for the saved profile data and the TLS base differ
void __fastcall FgChangeSource(tagARC *arc, tagBLOCK *block, tagFUNC *func)
{
    int extra = arc->field_10;
    tagBLOCK *dest = arc->destination;
    int low = 0, high = 0;
    int profile = 0;
    if (tls_1073c == 2) {
        low = arc->field_18;
        high = arc->field_1c;
        profile = arc->field_20;
    }
    GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc);
    tagARC *added = FgAddArc(func, block, dest);
    added->field_10 = extra;
    if (tls_1073c == 2) {
        added->field_18 = low;
        added->field_1c = high;
        added->field_20 = (unsigned char)profile;
    }
}

// @ 0x100b7280 open 85% layout: fresh allocation and profile restoration are cold in the original
void __fastcall FgChangeSink(tagARC *arc, tagBLOCK *block, tagFUNC *func)
{
    int extra = arc->field_10;
    tagBLOCK *src = arc->source;
    int low = 0, high = 0;
    int profile = 0;
    if (tls_1073c == 2) {
        low = arc->field_18;
        high = arc->field_1c;
        profile = arc->field_20;
    }
    GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc);
    tagFLOWGRAPH *graph = func->graph;
    tagARC *added = graph->freeArc;
    if (added)
        graph->freeArc = added->nextOut;
    else
        added = (tagARC *)getmem(graph->pool, graph->arcSize);
    added->nextOut = src->outgoing;
    added->nextIn = block->incoming;
    added->source = src;
    added->destination = block;
    src->outgoing = added;
    block->incoming = added;
    added->field_24 = -1;
    added->field_20 = 0;
    added->field_18 = 0;
    added->field_1c = 0;
    added->field_10 = extra;
    if (tls_1073c == 2) {
        added->field_18 = low;
        added->field_1c = high;
        added->field_20 = (unsigned char)profile;
    }
}

// @ 0x100b71c0 forced 0,1,2,3,4,5,6,8,10,12,14,17,13,9,7,11/15,16
void __fastcall FgMergeBlock(tagFUNC *func, tagBLOCK *first, tagBLOCK *second)
{
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    for (tagARC *arc = first->incoming; arc; ) {
        tagARC *next = arc->nextIn;
        FgChangeSink(arc, second, func);
        arc = next;
    }
    tagLOOP *loop = first->loop;
    if (loop && second->loop == loop) {
        if (loop->header == first)
            loop->header = second;
        if (loop->first == first)
            loop->first = second;
        if (loop->tail == first)
            LgUpdateTails(loop, second);
    }
    Tuple *marker = first->marker;
    unsigned char kind = marker->next->kind;
    _ReadWriteBarrier();
    if (kind == KIND_LABEL)
        marker->next->field_28 = (int)second;
    if (tls_1073c == 2 && second->hasProfile)
        second->nonReturnCount += PogoNonReturnCount(first->marker, first->last);
    FgDeleteBlock(func, first);
}
