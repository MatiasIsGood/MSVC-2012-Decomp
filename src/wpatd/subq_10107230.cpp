// @ 0x10107230 open 81% regalloc: both tuple loops are rotated the other way, the inner loop stays inline instead of moving out of line, and the tail keeps f in a different register
// WpaTDProcessFunc: whole-program analysis pass over one function: call sites first, then the
// per-block instruction walk, then the align/escape passes and the graph teardown.
#include "tuple.h"

struct tagSYMBOL;
struct GRNODE {
    GRNODE *next;                   // 0x00
};
struct tagGRAPH {
    GRNODE *first;                  // 0x00
};
struct tagFG {
    tagGRAPH g;                     // 0x00
};
struct tagFUNC {
    char pad_0[8];
    tagFG *fg;                      // 0x08
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                   // 0x1c
    Tuple *end;                     // 0x20
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern __declspec(thread) int tls_dcf4;
extern int g_103f9858;              // WpaSawIntrinsicAC

void __fastcall PtInlProcessCallSite(tagFUNC *f, Tuple *t, tagSYMBOL *feSym);
void __fastcall WpaTDEnterFunc(tagFUNC *f);
void __fastcall WpaTDProcessCallInstructionTarget(tagFUNC *f, tagBLOCK *blk, Tuple *t, tagSYMBOL *feSym);
void __fastcall WpaTDSimulateMemRefAlignInfoUse(tagFUNC *f);
void __fastcall ECGEscapeAnalysisProcessFunction(tagFUNC *f);
void __fastcall SsaOptimizeEnd(tagFUNC *f);
void __fastcall FgFreeExistingGraph(tagFUNC *f);
void __fastcall LayoutSetPogoLiveData(tagFUNC *f);

void __fastcall WpaTDProcessFunc(tagFUNC *f)
{
    for (Tuple *t = ((tagBLOCK *)f->fg->g.first)->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0xe)
            PtInlProcessCallSite(f, t, Tuple::GetCallFeSym(t));
    }
    WpaTDEnterFunc(f);
    for (GRNODE *b = f->fg->g.first; b; b = b->next) {
        tagBLOCK *blk = (tagBLOCK *)b;
        for (Tuple *t = blk->first->next; t != blk->end; t = t->next) {
            if (!(t->flags & 1))
                continue;
            if (t->kind == 0x12 && (t->intrinNum == 0xac || t->intrinNum == 0xad))
                g_103f9858 = 1;
            if (t->kind == 0xe)
                WpaTDProcessCallInstructionTarget(f, blk, t, Tuple::GetCallFeSym(t));
        }
    }
    if (PogoMasterFlag.value == 2)
        LayoutSetPogoLiveData(f);
    WpaTDSimulateMemRefAlignInfoUse(f);
    ECGEscapeAnalysisProcessFunction(f);
    if (tls_dcf4 && !FWvmSafe.value)
        SsaOptimizeEnd(f);
    FgFreeExistingGraph(f);
}
