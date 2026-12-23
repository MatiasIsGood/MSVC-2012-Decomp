// warn.obj, reader.obj and p2symtab.obj: the driver of the uninitialised-variable warning,
// the reader's tuple-stack generator and the maker of label symbols.
// The views below are per function; src/include has the full layouts.
#include "tuple.h"

// ---------------------------------------------------------------------------
// warn.obj
// ---------------------------------------------------------------------------

struct tagMOD {
    char field_0[0x388];
    unsigned flags_388;                            // 0x388
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                               // 0x00
    tagBLOCK *last;                                // 0x04
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                           // 0x08
    char field_c[0xd8];
    unsigned field_e4;                             // 0xe4
    unsigned field_e8;                             // 0xe8
};
struct tagBLOCK {
    char field_0[0x48];
    tagBV *field_48;                               // 0x48
};
struct tagBV {
    void *head;                                    // 0x00: the first node of the set
};

extern __declspec(thread) tagMOD *tls_850;          // the module
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) tagSYM **tls_11558;       // a symbol per automatic, by index

unsigned long EnumerateAutomatics();
char *getmem(unsigned pool, unsigned size);
void WrnUninitGenKill(tagFUNC *func, unsigned long count);
void PropagateLoopFilter(tagFUNC *func);
void PropagateSetsBackwards(tagBLOCK *block);
void PropagateSetsForwards(tagBLOCK *block, int restrictToLive);
tagBV *SbvCreateFrom(tagBV *bv);
void ComputeMinimalSets(tagBLOCK *block);
void LgFindReachableGraph(tagFLOWGRAPH *graph);
void EmitUninitWarnings(tagFUNC *func, tagBV *saved, unsigned long count, int flag);
void SbvFree(tagBV *bv);
void LgFreeReachInfoGraph(tagFLOWGRAPH *graph);
void WrnFixWVMEhFlow(tagFUNC *func);
