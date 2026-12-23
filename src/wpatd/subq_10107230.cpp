// @ 0x10107230 open 79% regalloc: the original keeps f in edi (ours esi), rotates the two tuple loops the other way and swaps the TLS base/index registers; the block set has no reference order to force
// wpatd.obj: process one function for the whole-program assembly-conservativeness analysis
// (2005 reference: wpatd.c WpaTDProcessFunc, adapted to the 17.00 split of the work).

struct Tuple;
struct tagBLOCK;
struct tagFLOWGRAPH;
struct tagSYMBOL;

class ValidateNoWorkerWrite;
class ValidateNoWorkerAccess;
template <class T, class V> class AccessControlled { public: T value; operator T() const { return value; } };

struct tagBLOCK {
    tagBLOCK *next;                 // 0x0
    char pad_4[0x18];
    Tuple *first;                   // 0x1c
    Tuple *end;                     // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x0
    tagBLOCK *last;                 // 0x4
};

struct tagFUNC {
    void *entry;                    // 0x0
    void *field_4;                  // 0x4
    tagFLOWGRAPH *graph;            // 0x8
};

struct Tuple {
    char pad_0[4];
    Tuple *next;                    // 0x4
    unsigned char kind;             // 0xc
    unsigned char iflags;           // 0xd
    char pad_e[0x48 - 0xe];
    unsigned short intrin;          // 0x48
};

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern int g_103f9858;              // WpaSawIntrinsicAC

tagSYMBOL *__fastcall GetCallFeSym(Tuple *call);
void __fastcall PtInlProcessCallSite(tagFUNC *func, Tuple *call, tagSYMBOL *target);
void __fastcall WpaTDEnterFunc(tagFUNC *f);
void __fastcall WpaTDProcessCallInstructionTarget(tagFUNC *func, tagBLOCK *block, Tuple *call, tagSYMBOL *target);
void __fastcall LayoutSetPogoLiveData(tagFUNC *f);
void __fastcall WpaTDSimulateMemRefAlignInfoUse(tagFUNC *func);
void __fastcall ECGEscapeAnalysisProcessFunction(tagFUNC *f);
void __fastcall SsaOptimizeEnd(tagFUNC *f);
void __fastcall FgFreeExistingGraph(tagFUNC *f);

void __fastcall WpaTDProcessFunc(tagFUNC *f)
{
    Tuple *t;
    tagBLOCK *b;

    for (t = f->graph->first->first; t != 0; t = t->next) {
        if (!(t->iflags & 1))
            continue;
        if (t->kind == 0xe) {
            tagSYMBOL *target = GetCallFeSym(t);
            PtInlProcessCallSite(f, t, target);
        }
    }
    WpaTDEnterFunc(f);
    for (b = f->graph->first->next; b != 0; b = b->next) {
        for (t = b->first->next; t != b->end; t = t->next) {
            if (!(t->iflags & 1))
                continue;
            if (t->kind == 0x12) {
                unsigned intrinsic = t->intrin;
                if (intrinsic == 0xac || intrinsic == 0xad)
                    g_103f9858 = 1;
            } else if (t->kind == 0xe) {
                tagSYMBOL *target = GetCallFeSym(t);
                WpaTDProcessCallInstructionTarget(f, b, t, target);
            }
        }
    }
    if (PogoMasterFlag.value == 2)
        LayoutSetPogoLiveData(f);
    WpaTDSimulateMemRefAlignInfoUse(f);
    ECGEscapeAnalysisProcessFunction(f);
    char *tls = *(char **)(__readfsdword(0x2c) + (unsigned)tls_index * 4);
    if (*(int *)(tls + 0xdcf4) != 0 && FWvmSafe.value == 0) {
        SsaOptimizeEnd(f);
        FgFreeExistingGraph(f);
    }
}
