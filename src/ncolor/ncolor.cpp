// build: ltcg
// The driver of the new register allocator: clear the per-thread state, run the analysis passes over
// the function's candidates, then free the scratch storage.

struct tagFLOWGRAPH;
struct tagNCOLLIFETIME;
struct tagBLOCK;

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned position;                              // 0x4
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *reach;                            // 0x8
};

enum tagMEMPOOL {
    MP_8 = 8,
    MP_9 = 9,
    MP_15 = 15,
};

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

struct Symbol {
    char pad[8];
    unsigned char kind;                             // 0x8
    char pad_9[0x2f];
    unsigned field_38;                              // 0x38
    unsigned field_3c;                              // 0x3c
    unsigned field_40;                              // 0x40
    unsigned field_44;                              // 0x44
    char pad_48[0x64 - 0x48];
};

struct SymBlock {
    SymBlock *next;                                 // 0x0
    char *end;                                      // 0x4
    char pad_8[4];
    Symbol symbols[1];                              // 0xc
};

struct TlsRoot {
    char pad[0x10];
    SymBlock *blocks;                               // 0x10
};

struct ThreadState {
    char pad_0[0xda24];
    unsigned field_da24;                            // 0xda24
    char pad_da28[0xdcbc - 0xda28];
    unsigned line;                                  // 0xdcbc
    char pad_dcc0[0xdcf4 - 0xdcc0];
    int optimizing;                                 // 0xdcf4
    char pad_dcf8[0xdd08 - 0xdcf8];
    int forSpeed;                                   // 0xdd08
    char pad_dd0c[0xf640 - 0xdd0c];
    void *candidates;                               // 0xf640
    void *field_f644;                               // 0xf644
    char pad_f648[0xf660 - 0xf648];
    unsigned field_f660;                            // 0xf660
    unsigned field_f664;                            // 0xf664
    void *field_f668;                               // 0xf668
    void *field_f66c;                               // 0xf66c
    char pad_f670[0xf678 - 0xf670];
    void *field_f678;                               // 0xf678
    unsigned tupleCount;                            // 0xf67c
    char pad_f680[0xf688 - 0xf680];
    void *field_f688;                               // 0xf688
    char pad_f68c[0xf694 - 0xf68c];
    unsigned field_f694;                            // 0xf694
    char pad_f698[0xf6a0 - 0xf698];
    void *field_f6a0;                               // 0xf6a0
    unsigned field_f6a4;                            // 0xf6a4
    unsigned field_f6a8;                            // 0xf6a8
    unsigned field_f6ac;                            // 0xf6ac
    int (*clusterCallback)(tagBLOCK *, unsigned);   // 0xf6b0
    char pad_f6b4[0xf6b8 - 0xf6b4];
    unsigned candidateCount;                        // 0xf6b8
    char pad_f6bc[0xf6d0 - 0xf6bc];
    void *field_f6d0;                               // 0xf6d0
    unsigned field_f6d4;                            // 0xf6d4
    char pad_f6d8[0xf6dc - 0xf6d8];
    unsigned field_f6dc;                            // 0xf6dc
    unsigned field_f6e0;                            // 0xf6e0
    char pad_f6e4[0x1073c - 0xf6e4];
    int pogoPhase;                                  // 0x1073c
    char pad_10740[0x11534 - 0x10740];
    TlsRoot *symTable;                              // 0x11534
    char pad_11538[0x1196c - 0x11538];
    unsigned field_1196c;                           // 0x1196c
};
__declspec(thread) ThreadState tls_0;

char *getmem(unsigned pool, unsigned size);
void freemem(tagMEMPOOL pool);
void LgFreeReachInfoGraph(tagFLOWGRAPH *);

int NColAddingLoopBodyToCluster(tagBLOCK *, unsigned);
int NColAddingHotTraceToCluster(tagBLOCK *, unsigned);
void NColBlockInfo(tagFUNC *);
void NColCanon(tagFUNC *);
void NColMdPerFuncInit(tagFUNC *);
unsigned NColInitializeSyms(tagFUNC *, unsigned *, unsigned *);
void NColDoLiveness(tagFUNC *, unsigned, unsigned);
void NColBuildTraces(tagFUNC *);
void NColBuildInfo(tagFUNC *, unsigned, unsigned);
void NColSubsumption(unsigned);
void NColFoldTooCheap(unsigned);
void NColBuildSpillAvoid(unsigned);
tagNCOLLIFETIME **NColPrioritizeCandidates(unsigned, unsigned);
void NColProcessCandidate(tagNCOLLIFETIME *);
void NColPostspill();
void NColInsertPhysregSpills(tagFUNC *);
void NColRewriteCandidate(tagNCOLLIFETIME *, tagFUNC *);
void NColSinkStores();
void NColAdjustTransferSpills(tagFUNC *);
void NColRemovePlaceholders(tagFUNC *);
void NColDetectDuplicateSpills(tagFUNC *);

// The body of zerosym.cpp (0x10179100, built for speed there too), so that the link knows that it leaves edx alone:
// NColor keeps its zero there over the call.
#pragma optimize("t", on)
__declspec(noinline) void NColZeroSymScratch(void)
{
    for (SymBlock *b = tls_0.symTable->blocks; b; b = b->next) {
        for (Symbol *s = b->symbols; (char *)s < b->end; s = (Symbol *)((char *)s + sizeof(Symbol))) {
            if (s->kind == 0x10)
                continue;
            s->field_38 = 0;
            s->field_3c = 0;
            s->field_40 = 0;
            s->field_44 = 0;
        }
    }
}
#pragma optimize("", on)

// @ 0x10066390 forced 0,5,6,11,14,15,19,20,21,22,24,27,16,17,18,12,13,25,26/1,2,3,4,7,8,9,10,23; shrinkwrap off
void NColor(tagFUNC *func)
{
    unsigned nregions;
    unsigned ntuples;

    freemem(MP_8);
    freemem(MP_9);
    tls_0.field_da24 = 0;
    tls_0.field_f660 = 0;
    tls_0.field_f664 = 0;
    tls_0.field_f694 = 0;
    tls_0.field_f6a4 = 0;
    tls_0.field_f6a8 = 0;
    tls_0.field_f6ac = 0;
    tls_0.field_f6d4 = 0;
    tls_0.field_f6dc = 0;
    tls_0.field_f6e0 = 0;

    if (tls_0.pogoPhase == 2 && tls_0.optimizing && !FWvmSafe.value && tls_0.forSpeed)
        tls_0.clusterCallback = NColAddingHotTraceToCluster;
    else
        tls_0.clusterCallback = NColAddingLoopBodyToCluster;

    NColZeroSymScratch();
    tls_0.field_1196c = 0;
    NColBlockInfo(func);
    NColCanon(func);
    NColMdPerFuncInit(func);
    unsigned ncandidates = NColInitializeSyms(func, &nregions, &ntuples);

    tls_0.candidateCount = ncandidates;
    tls_0.candidates = getmem(8, (ncandidates + 1) * 0x5c);
    tls_0.field_f644 = getmem(8, (nregions + 1) * 0xc);
    unsigned regionBytes = ntuples * 0x18;
    tls_0.field_f668 = getmem(8, regionBytes);
    tls_0.field_f66c = getmem(8, regionBytes);
    unsigned tupleCount = ntuples;
    unsigned symBytes = tupleCount * 4;
    tls_0.field_f678 = getmem(8, symBytes);
    tls_0.tupleCount = tupleCount;
    tls_0.field_f6d0 = getmem(8, 0x5b0);

    NColDoLiveness(func, ncandidates, tupleCount);
    if (tls_0.pogoPhase == 2 && tls_0.optimizing && !FWvmSafe.value && tls_0.forSpeed)
        NColBuildTraces(func);
    NColBuildInfo(func, ntuples, ncandidates);

    if (tls_0.optimizing && !FWvmSafe.value) {
        NColSubsumption(ncandidates);
        NColFoldTooCheap(ncandidates);
        tls_0.field_f688 = getmem(8, symBytes);
        NColBuildSpillAvoid(nregions);
        tls_0.field_f6a0 = getmem(8, 0x5b0);
    } else {
        tls_0.field_f688 = 0;
    }

    tagNCOLLIFETIME **ordered = NColPrioritizeCandidates(ncandidates, ntuples);
    for (tagNCOLLIFETIME **p = ordered; *p; ++p)
        NColProcessCandidate(*p);

    NColPostspill();
    tls_0.line = 0;
    NColInsertPhysregSpills(func);

    for (tagNCOLLIFETIME **p = ordered; *p; ++p)
        NColRewriteCandidate(*p, func);

    NColSinkStores();
    if (tls_0.field_f694)
        NColAdjustTransferSpills(func);
    if (tls_0.optimizing && !FWvmSafe.value)
        NColRemovePlaceholders(func);
    NColDetectDuplicateSpills(func);

    freemem(MP_8);
    freemem(MP_15);
    LgFreeReachInfoGraph(func->reach);
}

// walks.cpp's body (0x100c7ee0). Some function has to follow NColor, one that it does not refer to:
// tools/lib/linked.py ends a linked function where the next one starts, and would take NColor's cold piece for a part of
// the main one.
tagNCOLTUPNUMLIST *NColReverseTupNumList(tagNCOLTUPNUMLIST *list)
{
    tagNCOLTUPNUMLIST *prev = 0;
    while (list) {
        tagNCOLTUPNUMLIST *next = list->next;
        list->next = prev;
        prev = list;
        list = next;
    }
    return prev;
}
