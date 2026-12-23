// @ 0x1007a310 open 66% regalloc: prologue/frame differ (two push ecx vs sub esp,0x10), the TLS setup is scheduled after the saves instead of before, and the memRef/const tail blocks are allocated differently; the block order is profile-driven
#include "tuple.h"

struct tagBV;
struct tagSYMBOL;
struct tagGRAPH;
struct tagBLOCK;
struct tagFUNC;

struct tagWPACONSTINFO {
    unsigned char kind;
    char field_1[15];
};
struct tagBLOCK {
    tagBLOCK *next;        // 0x00
    char field_4[0x18];
    Tuple *marker;         // 0x1c
    Tuple *last;           // 0x20
};
struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;       // 0x08
    int field_c;           // 0x0c
    char field_10[0xd4];
    unsigned field_e4;     // 0xe4
};
struct tagMOD {
    char field_0[0x398];
    unsigned char field_398;   // 0x398
};
extern tagWPACONSTINFO *g_103f985c;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) tagMOD *tls_850;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
unsigned char WpaAnalyzeConstInfo(Tuple *, tagWPACONSTINFO *, int);
void WpaSSAConstPropOptOnFly(unsigned);
void WpaTDPrepareFuncForConstPropAnalysis();
void WpaTDPrepareFuncForRangePropAnalysis(tagFUNC *);
void WpaTDPrepareFuncForMemRefAlignAnalysis(tagFUNC *);
int WpaTDCollectMemRefAlignInfoInstr(Tuple *);
int WpaTDCollectSSAConstInfoInstr(Tuple *, int);

static __forceinline unsigned SsaNumber(Tuple *t)
{
    return (unsigned)t->field_14 >> 2;
}

// Collects the SSA-based information of a function: restrict facts, constants
// and ranges, then folds constants into their uses until nothing changes.
void __fastcall WpaTDCollectSSABasedInfo(tagFUNC *func, int arg2, int doConst, int arg4, int doRange)
{
    int changed = 0;
    int memRefAlign = 1;
    if (tls_123f4 != 0)
        memRefAlign = (tls_850->field_398 & 1) == 0;
    if (doConst)
        WpaTDPrepareFuncForConstPropAnalysis();
    if (doRange)
        WpaTDPrepareFuncForRangePropAnalysis(func);
    if (memRefAlign)
        WpaTDPrepareFuncForMemRefAlignAnalysis(func);
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        for (Tuple *instr = block->marker->next; instr != block->last; instr = instr->next) {
            if (!(instr->flags & TUPLE_IS_INSTR))
                continue;
            if (doConst && PogoMasterFlag.value != 1) {
                int r = WpaAnalyzeConstInfo(instr, g_103f985c, !((func->field_e4 >> 11) & 1));
                if (r) {
                    unsigned id = SsaNumber(instr->dst);
                    unsigned char kind = g_103f985c[id].kind;
                    if (kind == 1 || kind == 2)
                        WpaSSAConstPropOptOnFly(id);
                }
                changed |= r;
            }
            if (memRefAlign && PogoMasterFlag.value != 1) {
                if (WpaTDCollectMemRefAlignInfoInstr(instr))
                    changed = 1;
            }
        }
    }
    if (func->field_c != 0 && changed != 0) {
        do {
            changed = 0;
            for (tagBLOCK *block = func->graph->first; block; block = block->next) {
                for (Tuple *instr = block->marker->next; instr != block->last; instr = instr->next) {
                    if (!(instr->flags & TUPLE_IS_INSTR))
                        continue;
                    if (WpaTDCollectSSAConstInfoInstr(instr, !((func->field_e4 >> 11) & 1)))
                        changed = 1;
                }
            }
        } while (changed);
    }
}
