// The two sets at +0x10 and +0x14 of a block's allocation record track
// which neighbours have been seen and which can propagate through the block.
enum tagMEMPOOL { MP_8 = 8, MP_9 = 9 };
struct tagBV {
    void *head;
    signed char pool;
};
struct tagSBVNEXTPOS {
    void *node;
    unsigned low, high;
};

struct tagBLOCK;
struct tagARC {
    tagARC *nextOut, *nextIn;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[0xa8];
    int number;
    char field_bc[0x14];
    __int64 weight;                                    // 0xd0
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
};

union tagNCOLTRACE {
    tagBV *blocks;
    tagNCOLTRACE *next;
};
struct tagNCOLBLOCKDATA {
    int field_0[4];
    tagBV *seen, *propagate;
    char field_18[0x18];
    tagNCOLTRACE *trace;
};
struct TraceState {
    char pad[0xf648];
    tagNCOLBLOCKDATA *data;
    tagBLOCK **blocks;
    char field_f650[0x64];
    tagNCOLTRACE *freeTraces;
};
extern __declspec(thread) TraceState tls_0;

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFree(tagBV *);
void SbvFreeList(tagBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvMinus(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void NColInheritTrace(int, int);
void NColMergeTraces(int, int);

static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}

// @ 0x102211e0 exact
void NColBuildTraces(tagFUNC *func)
{
    tls_0.freeTraces = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        tagNCOLBLOCKDATA *data = &tls_0.data[b->number];
        if (data->seen) {
            SbvFreeList(data->seen);
            SbvFreeList(data->propagate);
        } else {
            data->seen = NewSet(MP_8);
            data->propagate = NewSet(MP_8);
        }
        SbvSetBit(data->seen, b->number);
        SbvSetBit(data->propagate, b->number);
    }

    tagBV *pending = NewSet(MP_9);
    tagSBVNEXTPOS pos;
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = func->graph->first; b; b = b->next) {
            SbvFreeList(pending);
            int number = b->number;
            tagNCOLBLOCKDATA *data = &tls_0.data[number];
            for (tagARC *a = b->incoming; a; a = a->nextIn)
                SbvOr(pending, tls_0.data[a->from->number].propagate);
            for (tagARC *a = b->outgoing; a; a = a->nextOut)
                SbvOr(pending, tls_0.data[a->to->number].propagate);
            SbvMinus(pending, data->seen);
            if (data->trace)
                SbvMinus(pending, data->trace->blocks);
            if (pending->head) {
                SbvOr(data->seen, pending);
                for (int i = SbvNextEx(pending, &pos); i != -1; i = SbvNextEx(0, &pos)) {
                    tagBLOCK *other = tls_0.blocks[i];
                    if (other->weight == b->weight)
                        NColMergeTraces(i, number);
                    else if (other->weight > b->weight) {
                        SbvSetBit(data->propagate, i);
                        changed = 1;
                    }
                }
            }
        }
    } while (changed);

    // Only strictly heavier neighbours outside the merged trace remain eligible.
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        int number = b->number;
        tagNCOLBLOCKDATA *data = &tls_0.data[number];
        if (data->trace)
            SbvMinus(data->seen, data->trace->blocks);
        for (int i = SbvNextEx(data->seen, &pos); i != -1; i = SbvNextEx(0, &pos))
            if (tls_0.blocks[i]->weight > b->weight)
                NColInheritTrace(number, i);
    }
    SbvFree(pending);
}
