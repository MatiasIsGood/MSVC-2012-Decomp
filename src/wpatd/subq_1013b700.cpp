// @ 0x1013b700 open 57% regalloc: reconstructed from the 2005 reference; the CGF_CANTFORCEDBL/bottom-up cold block and the [ebp-4] counter of the final loop are omitted, frame differs (525 vs 579 hot bytes)
// WpaTopDown: the whole-program-analysis top-down pass. Walks the entries after the
// bottom-up pass, runs the per-function SSA preparation and the compression of the
// collected parameter/global info, then clears the per-pass flags.
struct tagSYMLIST;
struct tagCGNODE;
struct tagSSRFUNC;
struct tagMODULE;

struct tagSYMLIST {
    tagSYMLIST *next;      // 0
    tagSSRFUNC *e;         // 4
};
struct tagCGNODE {
    tagCGNODE *next;       // 0
    char field_4[0x24];
    int field_28;          // 0x28
    int field_2c;          // 0x2c
    int field_30;          // 0x30
    int field_34;          // 0x34
    char field_38[0xc4];
    unsigned flags;        // 0xfc
};
struct tagSSRFUNC {
    char field_0[8];
    tagMODULE *module;     // 8
    char field_c[0x4c];
    tagCGNODE *cg;         // 0x58
    unsigned flags50;      // 0x5c
    char field_60[0x20];
    tagSSRFUNC *entryNext; // 0x80
    char field_84[0x2a];
    unsigned flagsB0;      // 0xae
};
struct tagMODULE {
    char field_0[0x18];
    int field_18;          // 0x18
    int field_1c;          // 0x1c
    char field_20[0x368];
    unsigned field_388;    // 0x388
};
struct ThreadState {
    char field_0[0x850];
    tagMODULE *module;     // 0x850
    void *modulename;      // 0x854
    char field_858[0xdcf4 - 0x858];
    int globoptFlag;       // 0xdcf4
    char field_dcf8[0xdd24 - 0xdcf8];
    tagSSRFUNC *entry;     // 0xdd24
    char field_dd28[0x1073c - 0xdd28];
    int pogoFlag;          // 0x1073c
};

extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

struct tagFUNC;
extern tagMODULE *Module;
extern void *Modulename;
extern tagSSRFUNC *Entry;
extern int NoCodeGenPass;
extern int WpaTDPass;
extern tagCGNODE *CGnodes;
extern int PogoMasterFlag;
extern tagSSRFUNC *Eentry_list;
extern void *WpaDynInitializerSideEffect;
extern void *WpaInitializedTrackableGlobals;
extern int FWvmSafe;
extern int FAnyGloboptEnabled;

void *getmem(int pool, unsigned size);
void freemem(int pool);
void WpaSbvMinusDestructive(void *, void *);
void ResetContext();
void startproc();
tagFUNC *dop2_GetInitialTuples();
void WpaTDProcessFunc(tagFUNC *);
void endproc();
void ECGFinalizeAfterWpaTopDown();
void PogoFunctionInit(tagSSRFUNC *);
void PogoDbCloseFunction();
void WpaCompressConstParamInfo(tagCGNODE *);
void WpaCompressConstGlobInfo(tagCGNODE *);
void WpaCompressRangeParamInfo(tagCGNODE *);
void WpaCompressMemRefAlignParamInfo(tagCGNODE *);
void PtInlDecision(tagCGNODE *);

void __fastcall WpaTopDown(tagSYMLIST *list)
{
    ThreadState *tls = (ThreadState *)((void **)__readfsdword(0x2c))[_tls_index];
    tagMODULE *savedModule = tls->module;
    NoCodeGenPass = 1;
    WpaTDPass = 1;
    for (tagCGNODE *cg = CGnodes; cg; cg = cg->next)
        cg->flags &= ~0x30;
    if (PogoMasterFlag == 0) {
        for (tagSSRFUNC *e = Eentry_list; e; e = e->entryNext) {
            if (!(e->module->field_388 & 4)) {
                tagSYMLIST *n = (tagSYMLIST *)getmem(0x12, 8);
                n->next = list;
                n->e = e;
                e->cg->flags &= ~0x30;
                list = n;
            }
        }
    }
    WpaSbvMinusDestructive(WpaInitializedTrackableGlobals, WpaDynInitializerSideEffect);
    ResetContext();
    for (; list; list = list->next) {
        Entry = list->e;
        Module = Entry->module;
        Modulename = *(void **)((char *)Module + 4);
        if ((Entry->flags50 & 0x20) && !(Module->field_388 & 4) &&
            (PogoMasterFlag != 1 || !(Entry->flagsB0 & 0x400))) {
            startproc();
            int savedPogo = 0;
            if (PogoMasterFlag != 0) {
                PogoFunctionInit(Entry);
                savedPogo = tls->pogoFlag;
            }
            tagFUNC *f = dop2_GetInitialTuples();
            if (PogoMasterFlag != 0)
                tls->pogoFlag = savedPogo;
            if (tls->globoptFlag != 0 && FWvmSafe == 0)
                FAnyGloboptEnabled = 1;
            if (f)
                WpaTDProcessFunc(f);
            if (PogoMasterFlag == 2)
                PogoDbCloseFunction();
            tls->pogoFlag = PogoMasterFlag;
            tls->module->field_18 = 0;
            tls->module->field_1c = 0;
            endproc();
            Entry = 0;
        }
    }
    for (tagCGNODE *cg = CGnodes; cg; cg = cg->next) {
        if (cg->field_28)
            WpaCompressConstParamInfo(cg);
        if (cg->field_2c)
            WpaCompressConstGlobInfo(cg);
        if (cg->field_34)
            WpaCompressRangeParamInfo(cg);
        if (cg->field_30)
            WpaCompressMemRefAlignParamInfo(cg);
        if (cg->flags & 0x100)
            PtInlDecision(cg);
        cg->flags &= ~0xc;
    }
    tls->module = savedModule;
    freemem(0x14);
    ECGFinalizeAfterWpaTopDown();
    WpaTDPass = 0;
    NoCodeGenPass = 0;
}

