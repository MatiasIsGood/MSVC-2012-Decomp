// @ 0x1017f9b0 open 94% regalloc: the TLS base/index registers are swapped, hadExitGotos and the remainder list trade ebx/edi, and the original keeps an unfolded +8 in the TLS address; layout of the exit-gotos tail inverted 94%
// ptinl.obj: shape of a partial inlinee (2005 reference: ptinl.c:77, split differently
// in 17.00; neighbours subq_1007a090-style field names).

struct tagBLOCK;
struct tagFLOWGRAPH;
struct tagBV;
struct tagBLOCKLIST;
struct tagSYMBOL;
struct tagCALLGRAPHNODE;

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; operator T() const { return value; } };

struct tagBLOCK {
    tagBLOCK *next;                 // 0x0
    tagBLOCK *prev;                 // 0x4
    tagBLOCK *preds;                // 0x8
    tagBLOCK *succs;                // 0xc
    char field_10[8];
    unsigned flags;                 // 0x18
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x0
    tagBLOCK *last;                 // 0x4
};

struct tagBV {
    char pad_0[4];
    unsigned char pool;             // 0x4
};

struct tagBLOCKLIST {
    tagBLOCK *block;
    tagBLOCKLIST *next;
    int field_8;
};

struct CGNODE {
    char pad_0[0x40];
    tagBV *shape;                   // 0x40
    char pad_44[0xb2 - 0x44];
    unsigned char field_b2;         // 0xb2
};

struct SSR_FUNC {
    char pad_0[0x58];
    CGNODE *cg;                     // 0x58
};

struct tagFUNC {
    SSR_FUNC *entry;                // 0x0
    char field_4[4];
    tagFLOWGRAPH *graph;            // 0x8
};

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);

extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

int __fastcall PtInlRemoveExitGotos(tagFUNC *f);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *f);
void __fastcall FgRemoveDuplicateArcs(tagFUNC *f);
void __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *entry, int first);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *graph);
void __fastcall LgFindReachableGraph(tagFLOWGRAPH *graph);
tagBV *__fastcall BvAllocPbv(unsigned pool);
int __fastcall PtInlFindInitialPartialInlinee(tagFUNC *fn, int *out);
void __fastcall SSSetEEAlwaysPartialInline(tagSYMBOL *entry, unsigned char value);
void __fastcall LgFreeReachInfoGraph(tagFLOWGRAPH *graph);
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *graph);
void __fastcall FgFreeExistingGraph(tagFUNC *f);
void __fastcall PtInlReplaceExitGotos(tagFUNC *f);
tagBLOCKLIST *__fastcall PtInlEnumRmdrEntries(tagFUNC *func);
unsigned char __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *entry);
void __fastcall PtInlEncodeDecodeShape(tagFUNC *f, tagBLOCKLIST **list, unsigned long *mask);
void __fastcall PtInlCollectBUInfo(tagFUNC *f, tagBLOCKLIST *list, int mask);
void __fastcall PtInlMarkInlinedCallees(tagFUNC *f);
void __fastcall SbvFreeList(tagBV *bv);

void __fastcall PtInlGetPartialInlineeShape(tagFUNC *f)
{
    int dummy;

    char *tls = *(char **)(__readfsdword(0x2c) + (unsigned)tls_index * 4);
    if (CGnodes == 0 || *(int *)(tls + 0xdd00) != 0 || PogoMasterFlag != 0) {
        SSSetEEAlwaysPartialInline((tagSYMBOL *)f->entry, 0);
        tagBV *shape = BvAllocPbv(5);
        shape->pool = 5;
        f->entry->cg->shape = shape;
        return;
    }

    int hadExitGotos = PtInlRemoveExitGotos(f);
    FgBuildFlowGraphMinimal(f);
    FgRemoveDuplicateArcs(f);
    FgNumberBlocksHelper(f->graph, (tagSYMBOL *)f->entry, 1);
    FgFindDominatorsGraph(f->graph);
    LgFindReachableGraph(f->graph);
    tagBV *shape = BvAllocPbv(5);
    shape->pool = 5;
    f->entry->cg->shape = shape;

    if (PtInlFindInitialPartialInlinee(f, &dummy) == 0) {
        SSSetEEAlwaysPartialInline((tagSYMBOL *)f->entry, 0);
        LgFreeReachInfoGraph(f->graph);
        FgFreeDomInfoGraph(f->graph);
        FgFreeExistingGraph(f);
        if (hadExitGotos)
            PtInlReplaceExitGotos(f);
        return;
    }

    tagBLOCKLIST *list = PtInlEnumRmdrEntries(f);
    if (list != 0) {
        if (SSGetEEAlwaysPartialInline((tagSYMBOL *)f->entry)) {
            CGNODE *cg = f->entry->cg;
            if (cg->field_b2 & 2)
                PtInlMarkInlinedCallees(f);
            else
                SbvFreeList(cg->shape);
        }
        PtInlEncodeDecodeShape(f, 0, 0);
        PtInlCollectBUInfo(f, list, dummy);
    } else if (hadExitGotos)
        PtInlReplaceExitGotos(f);

    LgFreeReachInfoGraph(f->graph);
    FgFreeDomInfoGraph(f->graph);
    FgFreeExistingGraph(f);
    if (hadExitGotos)
        PtInlReplaceExitGotos(f);
}
