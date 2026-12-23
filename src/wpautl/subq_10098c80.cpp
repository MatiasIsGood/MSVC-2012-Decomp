// @ 0x10098c80 open 84% regalloc: the original is profile-split (the pogo save/decorate path and the Seh/Eh tails are cold) and keeps phase in [ebp-4] with savedPogo reusing the fourth argument slot; ours keeps phase in [ebp-8], an extra push ecx frame slot, and lays the pogo block out hot. Structure follows the 2005 source adapted to the 2012 calls (tls_1073c is PogoFlag, tls_dcd0 CurFunc).
// WpaInitialOptsAndSetup: the per-function set-up the bottom-up pass and the
// global optimizer share, wpautl.obj.
#pragma warning(disable: 4091)

class Tuple;

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                                   // +0x1c
};
struct tagGRAPH {
    tagBLOCK *entry;                                // +0
};
struct tagFUNC {
    char pad_0[8];
    tagGRAPH *graph;                                // +8
    char pad_c[0x20];
    void *regionTree;                               // +0x2c
    char pad_30[0xb4];
    unsigned flags;                                 // +0xe4
};

enum WPA_PHASE { WPA_PHASE_0 };

struct ThreadState {
    char pad_0[0xdcd0];
    tagFUNC *curFunc;                               // +0xdcd0
    char pad_dcd4[0xdcf4 - 0xdcd4];
    int field_dcf4;                                // +0xdcf4
    char pad_dcf8[0x1073c - 0xdcf8];
    int pogoFlag;                                  // +0x1073c
    char pad_10740[0x10748 - 0x10740];
    int field_10748;                               // +0x10748
    char pad_1074c[0x123f4 - 0x1074c];
    int field_123f4;                               // +0x123f4
};
extern __declspec(thread) ThreadState tls_0;

extern int WpaBUPass;
extern int PogoMasterFlag;
extern int FWvmSafe;

void PtInlInitialTest(tagFUNC *);
void PogoPrepReadDataSets(tagFUNC *);
void PogoDecorateFG(tagFUNC *);
void RgnCreateRegionTree(tagFUNC *);
void postprocess_SEH(tagFUNC *);
void ItfWPAfBuildInterference(tagFUNC *, WPA_PHASE);
int ComputeAddressTaken(tagFUNC *, Tuple *);
void SehAddOptConstraints(tagFUNC *);
void WpaSimulateWrnEmitWarnings(tagFUNC *);
void EhStateNumbering(tagFUNC *);
void EhSynchronousCleanup(tagFUNC *);
void WpaRemoveNoiseTuples(tagFUNC *);
void FgSimpleFoldCmps(tagFUNC *);
void FgBuildFlowGraph(tagFUNC *, int);
void RgnFinishInitialEHCleanup(tagFUNC *);
void FgDFOReorderLoopRecogEx(tagFUNC *, int, int);
void PtInlComputeBenefit(tagFUNC *);
void RgnCleanupInitialEh(tagFUNC *);

void __fastcall WpaInitialOptsAndSetup(tagFUNC *f, WPA_PHASE phase, int skipPogo, int noFlow)
{
    int savedPogo;

    tls_0.curFunc = f;
    if (WpaBUPass != 0)
        PtInlInitialTest(f);
    if (PogoMasterFlag == 0) {
        if (skipPogo != 0) {
            savedPogo = tls_0.pogoFlag;
            tls_0.pogoFlag = 0;
        }
    } else {
        if (WpaBUPass != 0 && PogoMasterFlag == 2)
            PogoPrepReadDataSets(f);
        if (tls_0.pogoFlag != 0 && skipPogo == 0) {
            if (noFlow == 0)
                PogoDecorateFG(f);
        } else if (skipPogo != 0) {
            savedPogo = tls_0.pogoFlag;
            tls_0.pogoFlag = 0;
        }
    }
    if (tls_0.field_123f4 == 0)
        RgnCreateRegionTree(f);
    if (f->flags & 0x4000000)
        postprocess_SEH(f);
    ItfWPAfBuildInterference(f, phase);
    ComputeAddressTaken(f, f->graph->entry->first);
    if (!(f->flags & 0x200000) && !(f->flags & 0x8800000)) {
        if (f->flags & 0x4000000)
            SehAddOptConstraints(f);
        if (tls_0.pogoFlag == 2)
            WpaSimulateWrnEmitWarnings(f);
        if (f->flags & 0x4a00000)
            EhStateNumbering(f);
        if (!(tls_0.field_dcf4 == 0 || FWvmSafe != 0 || noFlow != 0)) {
            WpaRemoveNoiseTuples(f);
            FgSimpleFoldCmps(f);
            if (tls_0.pogoFlag == 2)
                tls_0.field_10748 = 1;
            else
                FgBuildFlowGraph(f, 0);
            if (tls_0.field_123f4 == 0)
                RgnFinishInitialEHCleanup(f);
            if (tls_0.field_dcf4 != 0 && FWvmSafe == 0 && noFlow == 0) {
                FgDFOReorderLoopRecogEx(f, 1, 0);
                if (PogoMasterFlag == 0)
                    PtInlComputeBenefit(f);
            }
        }
    } else {
        if ((f->flags & 0x20) && (f->flags & 0x200000))
            EhSynchronousCleanup(f);
        if (f->flags & 0x8a00000)
            EhStateNumbering(f);
    }
    if ((f->flags & 0x800000) && f->regionTree != 0)
        RgnCleanupInitialEh(f);
    if (skipPogo != 0)
        tls_0.pogoFlag = savedPogo;
}
