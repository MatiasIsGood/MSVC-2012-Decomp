// dop2 (main.obj): drive one compilation - open the IL streams, build the call graph, run WPA under LTCG,
// then hand the function list to the per-function pipeline.
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

struct tagMODULE {
    tagMODULE *next;                // 0x00
    char *name;                     // 0x04
    char pad_8[0x254 - 8];
    int field_254;                  // 0x254
    int field_258;                  // 0x258
    char pad_25c[0x268 - 0x25c];
    int field_268;                  // 0x268
    char pad_26c[0x274 - 0x26c];
    int field_274;                  // 0x274
    char pad_278[0x388 - 0x278];
    unsigned flags444;              // 0x388
    char pad_38c[0x398 - 0x38c];
    unsigned flags454;              // 0x398
};

// The thread's compiler state: Module at 0x850, Modulename at 0x854, LineOffset at 0xdcbc.
extern __declspec(thread) char tls_8[];

extern tagMODULE *ModListHead;
extern int Ltcg;
extern int CGnodes;
extern int Fcvtcil;
extern int BGIEnabled;
extern int UseNewColor;
extern volatile long AbortInProgress;
extern int FAnyGloboptEnabled;
extern int totalNumberOfMnFunc;
extern int totalNumberOfFunc;
extern int g_103e802c;
extern int g_103e8024;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern const char *g_1001770c;
extern const char *g_10017718;

void __fastcall CreateSpecialSymbols();
void __fastcall ExitPass(unsigned long);
void *__fastcall ModGetILMap(void *map, int a, int b, int c);
void __fastcall IlOpen(void *map, const char *name);
void __fastcall IMetaLoadALink();
void __fastcall IMetaGetImportedMetaData();
void __fastcall ooBuildInheritanceGraph(tagMODULE *m);
void __fastcall ModFreePendingNativeSymsReplacedByManaged();
void __fastcall IMetaCloseImportedScopes();
void __fastcall IMetaReleaseDispenserAndAlink();
void __fastcall freemem(unsigned size);
void __fastcall WpaPrePass();
void __fastcall WpaClearScratchFields();
void __fastcall LtcgUpdateStatus();
void __fastcall SsrOrderInitializer();
void __fastcall CgBuildCallGraph();
void __fastcall InlInit();
void __fastcall ItfInit();
void __fastcall RtcInitSeg();
void __fastcall EncInit();
void __fastcall NColMdInitialize();
void __fastcall LiInit();
void __fastcall MscStoreMnUnmRatio();
void __fastcall DoMultithreadedCompilation();
void __fastcall PogoCgWpaPostPass();
void __fastcall BGIGlobalAnalysis();
void __fastcall BGIInit();
void __fastcall MscMakeDummyFuncSymbol();
void __cdecl warning(int, int);

// @ 0x100fb730 open 72% regalloc: full pipeline reconstructed in the original order from the listing plus the 2005 dop2; the original is a profiled build (eager callee-saved pushes, out-of-line module loop) so registers and block layout differ
void __fastcall dop2(void)
{
    char *state = tls_8;
    int metaLoaded = 0;
    tagMODULE *m;

    __assume(state != 0);
    if (Ltcg == 0) {
        for (m = ModListHead; (*(tagMODULE **)&state[0x850] = m) != 0;
             m = (*(tagMODULE **)&state[0x850])->next) {
            *(char **)&state[0x854] = (*(tagMODULE **)&state[0x850])->name;
            if (!((*(tagMODULE **)&state[0x850])->flags444 & 4)) {
                IlOpen(ModGetILMap(&(*(tagMODULE **)&state[0x850])->field_274,
                                   (*(tagMODULE **)&state[0x850])->field_254,
                                   (*(tagMODULE **)&state[0x850])->field_258, 2), g_1001770c);
                IlOpen(ModGetILMap(&(*(tagMODULE **)&state[0x850])->field_268,
                                   (*(tagMODULE **)&state[0x850])->field_254,
                                   (*(tagMODULE **)&state[0x850])->field_258, 1), g_10017718);
            }
        }
    }
    CreateSpecialSymbols();
    if (AbortInProgress)
        ExitPass(0x80);
    *(int *)&state[0xdcbc] = 0;
    *(tagMODULE **)&state[0x850] = ModListHead;
    if (*(tagMODULE **)&state[0x850] != 0) {
        do {
            *(char **)&state[0x854] = (*(tagMODULE **)&state[0x850])->name;
            if (((*(tagMODULE **)&state[0x850])->flags454 & 2)
                && !((*(tagMODULE **)&state[0x850])->flags444 & 4)) {
                if (!metaLoaded) {
                    IMetaLoadALink();
                    IMetaGetImportedMetaData();
                    metaLoaded = 1;
                }
                ooBuildInheritanceGraph(*(tagMODULE **)&state[0x850]);
            } else if ((*(tagMODULE **)&state[0x850])->flags454 & 8) {
                ModFreePendingNativeSymsReplacedByManaged();
            }
            *(tagMODULE **)&state[0x850] = (*(tagMODULE **)&state[0x850])->next;
        } while (*(tagMODULE **)&state[0x850] != 0);
        if (metaLoaded) {
            IMetaCloseImportedScopes();
            IMetaReleaseDispenserAndAlink();
            freemem(0x20);
        }
    }
    *(int *)&state[0xdcbc] = 0;
    if (Ltcg != 0 && Fcvtcil == 0) {
        if (AbortInProgress)
            ExitPass(0x80);
        *(int *)&state[0xdcbc] = 0;
        WpaPrePass();
        *(int *)&state[0xdcbc] = 0;
        WpaClearScratchFields();
    }
    if (CGnodes == 0) {
        SsrOrderInitializer();
    } else {
        if (AbortInProgress)
            ExitPass(0x80);
        *(int *)&state[0xdcbc] = 0;
        CgBuildCallGraph();
        *(int *)&state[0xdcbc] = 0;
    }
    InlInit();
    *(tagMODULE **)&state[0x850] = ModListHead;
    ItfInit();
    RtcInitSeg();
    if (Ltcg != 0) {
        LtcgUpdateStatus();
        if (PogoMasterFlag.value == 1 && !FAnyGloboptEnabled)
            warning(1, 0x3c4);
    }
    if (BGIEnabled != 0) {
        if (AbortInProgress)
            ExitPass(0x80);
        *(int *)&state[0xdcbc] = 0;
        BGIInit();
        *(int *)&state[0xdcbc] = 0;
    }
    if (AbortInProgress)
        ExitPass(0x80);
    *(int *)&state[0xdcbc] = 0;
    EncInit();
    *(int *)&state[0xdcbc] = 0;
    if (BGIEnabled != 0)
        BGIGlobalAnalysis();
    if (PogoMasterFlag.value != 0)
        PogoCgWpaPostPass();
    if (UseNewColor != 0) {
        *(tagMODULE **)&state[0x850] = ModListHead;
        NColMdInitialize();
    }
    if (Ltcg != 0)
        PogoCgWpaPostPass();
    LiInit();
    totalNumberOfMnFunc = 0;
    g_103e802c = 0;
    totalNumberOfFunc = 0;
    g_103e8024 = 0;
    if (CGnodes != 0) {
        *(tagMODULE **)&state[0x850] = ModListHead;
        MscMakeDummyFuncSymbol();
    } else {
        DoMultithreadedCompilation();
    }
    MscStoreMnUnmRatio();
}
