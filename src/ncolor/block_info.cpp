// Prepare block numbering, dominance information and per-block allocator state.
struct tagSYMBOL;
struct tagHOTZONE;
struct tagNCOLTUPNUMLIST;
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0xb4];
    unsigned number;
};
struct tagFLOWGRAPH {
    tagBLOCK *first, *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char pad_4[4];
    tagFLOWGRAPH *graph;
};
struct BlockLiveness {
    char fields[0x34];
};
struct BlockCluster {
    char fields[0x18];
};
struct BlockRange {
    char fields[0x10];
};
struct AllocatorTls {
    char pad_0[0xdcf4];
    // The cold annotation path reads this flag again after the entry test.
    // Volatile preserves that reload in a standalone compilation.
    volatile int enabled;
    char pad_dcf8[0xdd08 - 0xdcf8];
    int fastCost;
    char pad_dd0c[0xf648 - 0xdd0c];
    BlockLiveness *liveness;
    tagBLOCK **blocks;
    char pad_f650[0x30];
    BlockCluster *clusters;
    tagNCOLTUPNUMLIST **appearances;
    char pad_f688[4];
    BlockRange *ranges;
    unsigned count;
    char pad_f694[8];
    unsigned *field_f69c;
    char pad_f6a0[0xc];
    tagHOTZONE *zones;
    char pad_f6b0[0x1073c - 0xf6b0];
    int profile;
    char pad_10740[0xc];
    int deferAnnotation;
};
__declspec(thread) AllocatorTls tls_0;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
char *getmem(unsigned, unsigned);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void FgBuildFlowGraph(tagFUNC *, int);
void FgDFOReorderLoopRecogEx(tagFUNC *, int, int);
void FgRemoveDuplicateArcs(tagFUNC *);
void NColBuildHotZones(tagFUNC *);
int NColForceSinkAndLandingPads(tagHOTZONE *, tagFUNC *);
void LgFindReachableGraph(tagFLOWGRAPH *);
void FgFindPostDominators(tagFUNC *);
void FgFreeDomInfoGraph(tagFLOWGRAPH *);
void FgFindDominatorsGraph(tagFLOWGRAPH *);
int PogoFgAnnotateFlowGraph(tagFUNC *);

// @ 0x10081e50 forced 0,14,15,16,17,18,1,2,6,11,13,12/3,4,5,7,8,9,10; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1; frame align pad
void NColBlockInfo(tagFUNC *func)
{
    if (!tls_0.enabled || FWvmSafe.value) {
        FgBuildFlowGraphMinimal(func, false);
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
    } else {
        if (tls_0.profile == 2 && tls_0.enabled && tls_0.fastCost)
            tls_0.deferAnnotation = 1;
        FgBuildFlowGraph(func, 0);
        FgDFOReorderLoopRecogEx(func, 0, 1);
        if (tls_0.profile == 2 && tls_0.enabled && !FWvmSafe.value && tls_0.fastCost) {
            tls_0.deferAnnotation = 0;
            PogoFgAnnotateFlowGraph(func);
        }
        FgRemoveDuplicateArcs(func);
        NColBuildHotZones(func);
        if (NColForceSinkAndLandingPads(tls_0.zones, func)) {
            FgFreeDomInfoGraph(func->graph);
            FgNumberBlocksHelper(func->graph, func->symbol, 1);
            FgFindDominatorsGraph(func->graph);
        }
        LgFindReachableGraph(func->graph);
        FgFindPostDominators(func);
    }

    unsigned count = func->graph->last->number + 1;
    tls_0.count = count;
    tls_0.liveness = (BlockLiveness *)getmem(8, count * sizeof(BlockLiveness));
    tls_0.blocks = (tagBLOCK **)getmem(8, count * sizeof(tagBLOCK *));
    unsigned i = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next)
        tls_0.blocks[i++] = b;
    tls_0.ranges = (BlockRange *)getmem(8, count * sizeof(BlockRange));
    tls_0.field_f69c = (unsigned *)getmem(8, count * sizeof(unsigned));
    tls_0.clusters = (BlockCluster *)getmem(8, count * sizeof(BlockCluster));
    tls_0.appearances = (tagNCOLTUPNUMLIST **)getmem(8, count * sizeof(tagNCOLTUPNUMLIST *));
}
