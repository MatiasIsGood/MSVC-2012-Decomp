// The dominator tree, and a new entry in the table of definitions for a forward edge.
struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    tagBLOCK *prev;                                     // 0x04
    int field_8[0x1a];                                  // 0x08
    tagBLOCK *field_70;                                 // 0x70, zero for the blocks collected below
};

struct tagGRAPH {
    tagBLOCK *first;                                    // 0x00
    tagBLOCK *last;                                     // 0x04
};

struct tagFUNC {
    int field_0[2];                                     // 0x00
    tagGRAPH *graph;                                    // 0x08
};

struct tagBV {
    int field_0;                                        // 0x00
    int pool : 8;                                       // 0x04
    unsigned size : 24;
};

enum tagMEMPOOL { MEMPOOL_17 = 0x17 };

struct SsaUse;
struct SsaDefUses {
    unsigned count;                                     // 0x0
    unsigned capacity;                                  // 0x4
    SsaUse *list;                                       // 0x8, two words each
};

extern __declspec(thread) unsigned tls_dc50;            // the number of blocks
extern __declspec(thread) SsaDefUses *tls_114cc;        // the uses, by definition number
extern __declspec(thread) tagBLOCK **tls_114d0;         // blocks without a field_70
extern __declspec(thread) unsigned tls_114d4;           // and how many
extern __declspec(thread) unsigned tls_114dc;           // the last definition number
extern __declspec(thread) unsigned tls_114e0;           // the room in tls_114cc
extern __declspec(thread) char *tls_114ec;
extern __declspec(thread) char *tls_114f0;
extern __declspec(thread) tagBV *tls_114f4;

char *getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void GrInitUnvisited(tagGRAPH *graph);
void GrInitUnvisited2(tagGRAPH *graph);
void SsaDeriveDomTree(tagBLOCK *block);

// @ 0x10084c10 forced 0,4,1,3,2,5; frame align pad; order 0 13 < 14; order 0 7 < 8; order 0 19 < 20
void SsaComputeDomTree(tagFUNC *func)
{
    tls_114d4 = 0;
    tls_114d0 = (tagBLOCK **)getmem(MEMPOOL_17, tls_dc50 * sizeof(tagBLOCK *));
    tls_114ec = getmem(MEMPOOL_17, tls_dc50 * 4);
    tls_114f0 = getmem(MEMPOOL_17, tls_dc50 * 4);
    tagBV *bv = BvAllocPbv(MEMPOOL_17);
    bv->pool = MEMPOOL_17;
    tls_114f4 = bv;
    GrInitUnvisited(func->graph);
    GrInitUnvisited2(func->graph);
    SsaDeriveDomTree(func->graph->first);
    for (tagBLOCK *block = func->graph->last; block; block = block->prev) {
        if (!block->field_70) {
            tls_114d0[tls_114d4] = block;
            ++tls_114d4;
        }
    }
}

// @ 0x1008f680 open 74% schedule: the loads and stores of the thread's variables change places, as in SsaComputeDomTree
unsigned SsaAddForwardEdge()
{
    unsigned last = tls_114dc;
    if (last + 2 == tls_114e0) {
        unsigned room = tls_114e0 * 6 / 5;
        if (room < last + 12)
            room = last + 12;
        SsaDefUses *table = (SsaDefUses *)getmem(0x1a, room * sizeof(SsaDefUses));
        memcpy(table, tls_114cc, (tls_114dc + 2) * sizeof(SsaDefUses));
        tls_114e0 = room;
        tls_114cc = table;
    }
    unsigned defNo = ++tls_114dc;
    tls_114cc[defNo].capacity = 2;
    tls_114cc[defNo].count = 0;
    tls_114cc[defNo].list = (SsaUse *)getmem(0x1a, 2 * 8);
    return defNo;
}
