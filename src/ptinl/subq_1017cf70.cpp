// @ 0x1017cf70 open 89% layout: profile-moved cold blocks; TLS base kept in edi instead of rematerialised; dead stack slot of set_ipPtlInlineeNoReturn not reproduced
// Cuts the remainder (everything after the inlinee) out of func, from ptinl.obj.
struct tagBV;
struct tagSBV;
struct tagFUNC;
struct tagBLOCK;
struct tagBLOCKLIST;
struct tagSYMBOL;
class BottomUpInformation;

struct tagBV {
    tagSBV *head;
    int field_4;
};
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
};
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char field_4[0x14];
    unsigned flags;                 // 0x18
    char field_1c[0x8c];
    tagBV *reach;                   // 0xa8
    char field_ac[0xc];
    int number;                     // 0xb8
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagBLOCKLIST {
    tagBLOCK *block;
    tagBLOCKLIST *next;
};

class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
    void set_ipPtlInlineeNoReturn(bool value);
};
struct tagFUNCINFO {
    char field_0[0x40];
    tagBV *shape;                   // 0x40
    char field_44[0xc];
    BottomUpInformation bottomUp;   // 0x50
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x10];
    unsigned char storage;          // 0x34
    char field_35[6];
    unsigned bits;                  // 0x3b
    char field_3f[0x19];
    tagFUNCINFO *info;              // 0x58
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *entry;               // 0x00
    int field_4;
    tagFLOWGRAPH *graph;            // 0x08
    char field_c[0xd8];
    unsigned flags_e4;              // 0xe4
};

struct ThreadState {
    char pad_0[0x10734];
    int field_10734;               // profile mode / Pogo flag
};
extern __declspec(thread) ThreadState tls_8;   // the thread's compiler state at TLS offset 8

void FgBuildFlowGraphMinimal(tagFUNC *, bool);
typedef void (__fastcall *FnFgBuildFlowGraphMinimal)(tagFUNC *);
void FgFreeExistingGraph(tagFUNC *);
void InlCollectInfo(tagFUNC *);
int PtInlRemoveExitGotos(tagFUNC *);
void FgRemoveDuplicateArcs(tagFUNC *);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void LgFindReachableGraph(tagFLOWGRAPH *);
void GrInitUnvisited(tagFLOWGRAPH *);
void GrInitUnvisited2(tagFLOWGRAPH *);
void PogoInlineDecodeAllEntries(tagFUNC *, tagBLOCKLIST **, unsigned long *);
unsigned char FbvTestBit(tagBV *, unsigned long);
void PtInlEncodeDecodeShape(tagFUNC *, tagBLOCKLIST **, unsigned long *);
void PtInlDoInlineeClosure(tagFUNC *, tagBLOCK *);
void PtInlDoRemainderClosure(tagFUNC *, tagBLOCKLIST *);
void PtInlFinishRemainder(tagFUNC *, tagBLOCKLIST *, unsigned long);
void LgFreeReachInfoGraph(tagFLOWGRAPH *);
void PtInlReplaceExitGotos(tagFUNC *);
int MscCheckNoReturnBlock(tagBLOCK *);

tagFUNC *PtInlGetRemainder(tagFUNC *func)
{
    tagBLOCKLIST *list = 0;
    unsigned long mask = 0;
    int hadGotos = 0;

    // The whole-program link drops the second argument FgBuildFlowGraphMinimal never reads.
    ((FnFgBuildFlowGraphMinimal)FgBuildFlowGraphMinimal)(func);
    InlCollectInfo(func);
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (func->entry->info->shape->head != 0 || state->field_10734 != 0) {
        hadGotos = PtInlRemoveExitGotos(func);
        if (hadGotos != 0)
            ((FnFgBuildFlowGraphMinimal)FgBuildFlowGraphMinimal)(func);
        FgRemoveDuplicateArcs(func);
        FgNumberBlocksHelper(func->graph, func->entry, 1);
        LgFindReachableGraph(func->graph);
        GrInitUnvisited(func->graph);
        GrInitUnvisited2(func->graph);
        if (state->field_10734 == 2) {
            PogoInlineDecodeAllEntries(func, &list, &mask);
            for (tagBLOCK *g = func->graph->first; g != 0; g = g->next)
                if (FbvTestBit(g->reach, func->graph->first->number))
                    g->flags |= 1;
        } else {
            PtInlEncodeDecodeShape(func, &list, &mask);
            PtInlDoInlineeClosure(func, func->graph->first);
        }
        PtInlDoRemainderClosure(func, list);
        PtInlFinishRemainder(func, list, mask);
        LgFreeReachInfoGraph(func->graph);
        if (hadGotos != 0)
            PtInlReplaceExitGotos(func);
        if ((func->flags_e4 & 0x80000) != 0
            || (!(func->entry->flags & 0x80)
                && (func->entry->storage != 4 || !(func->entry->bits & 0x8000)
                    || !func->entry->info->bottomUp.get_ipIsNoReturn()))) {
            if (hadGotos != 0)
                ((FnFgBuildFlowGraphMinimal)FgBuildFlowGraphMinimal)(func);
            if (MscCheckNoReturnBlock(func->graph->last) != 0)
                func->entry->info->bottomUp.set_ipPtlInlineeNoReturn(true);
        }
        FgFreeExistingGraph(func);
    }
    return func;
}
