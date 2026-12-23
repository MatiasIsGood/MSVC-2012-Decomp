// The start of a function: clears what Pogo keeps for it, and finds its profile.
struct tagSYMBOL;
#pragma pack(push, 1)
struct tagMOD {
    int field_0;
    char *name;                                         // 0x4
    char field_8[0x2f0 - 8];
    void *database;                                     // 0x2f0: the module in the profile database
};
struct tagCALLGRAPHNODE {
    char field_0[0xfc];
    unsigned flags_fc;                                  // 0xfc
};
struct tagSYMBOL {
    int field_0;
    char *name;                                         // 0x4
    tagMOD *module;                                     // 0x8
    char field_c[0x58 - 0xc];
    tagCALLGRAPHNODE *node;                             // 0x58
    char field_5c[0xae - 0x5c];
    unsigned flags_ae;                                  // 0xae
};
#pragma pack(pop)
enum { CGN_800 = 0x800, CGN_NO_DECISIONS = 0x10000 };
enum { SYM_NO_POGO = 0x80, SYM_400 = 0x400, SYM_NOT_PROBED = 0x800 };

struct tagPOGOCALLSITE {
    int field_0;
    int field_4;
    int field_8[2];
    int field_10;
    int field_14[2];
    int field_1c;
    int field_20;
    int field_24[5];
    unsigned flags_38;                                  // 0x38
};
union PGDFunctionFlags {
    unsigned short all;
    struct {
        unsigned speed : 1;
    };
};
struct PGDFunctionHeader {
    char field_0[0x16];
    unsigned short flags;                               // 0x16, PGDFunctionFlags
    unsigned short linkOrder;                           // 0x18
};
struct tagPGDFUNCRECORD;

template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;     // 1: instrument, 2: optimise with a profile
extern AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;
extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;
extern AccessControlled<int, ValidateNoWorkerWrite> WpaTDPass;

struct ThreadBlock {
    char field_0[0x850];
    tagMOD *module;                                     // 0x850
    char field_854[0xdd08 - 0x854];
    int optimizeSpeed;                                  // 0xdd08
    char field_dd0c[0x1073c - 0xdd0c];
    int mode;                                           // 0x1073c: PogoMasterFlag, or 0 for a function Pogo leaves alone
    int field_10740;
    int field_10744;
    int field_10748;
    int field_1074c;
    int field_10750;
    int field_10754;
    int field_10758;
    int field_1075c;
    int usingSweepData;                                 // 0x10760
    int field_10764;
    int field_10768[2];
    int field_10770;
    int field_10774;
    int field_10778;
    int field_1077c;
    tagPOGOCALLSITE ownSite;                            // 0x10780: the call site of functions that are not inlined
    int field_107bc;
    tagPOGOCALLSITE *callsite;                          // 0x107c0
    int field_107c4;
    int field_107c8;
    int field_107cc;
    int field_107d0;
    int field_107d4;
    int field_107d8;
    int linkOrder;                                      // 0x107dc
    int field_107e0;
    int field_107e4;
    int field_107e8;
    int field_107ec;
    int field_107f0;
    int field_107f4;
    int field_107f8;
    int field_107fc;
    int field_10800;
    int field_10804;
    int notProfiled;                                    // 0x10808
    int field_1080c;
    int field_10810;
    PGDFunctionHeader *profile;                         // 0x10814
    char field_10818[0x108b4 - 0x10818];
    int field_108b4;
};
extern __declspec(thread) ThreadBlock tls_0;

char *und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoWriteLog(const char *, ...);
int __cdecl PogoPrint(int, const char *, ...);
tagPGDFUNCRECORD *PogoLocateFunction(tagSYMBOL *, int, tagMOD *);
extern "C" __declspec(dllimport) void __stdcall PogoDbSetLogicalModule(void *);
extern "C" __declspec(dllimport) void __stdcall PogoDbStartNewFunction();
enum { LOG_ALL = 0x7f };

static __forceinline void LogCompiling(const char *undecorated, const char *name, tagMOD *module)
{
    PogoWriteLog("\n-------------------------------------------------\nCompiling: %s (%s)\n(CONTEXT_VAR(Module) %s)\n",
                 undecorated, name, module->name);
}

// @ 0x10203ec0 exact
void PogoFunctionInit(tagSYMBOL *symbol)
{
    tls_0.callsite = &tls_0.ownSite;
    tls_0.callsite->field_0 = 0;
    tls_0.callsite->field_4 = 0;
    tls_0.callsite->field_10 = 0;
    tls_0.callsite->flags_38 &= ~2;
    tls_0.field_10778 = 0;
    tls_0.field_1077c = 0;
    tls_0.field_1080c = 0;
    tls_0.field_10748 = 0;
    tls_0.field_107ec = 0;
    tls_0.field_107c8 = 0;
    tls_0.field_10744 = 0;
    tls_0.field_107fc = 0;
    tls_0.field_1074c = 0;
    tls_0.field_107cc = 0;
    tls_0.field_107d0 = 0;
    tls_0.field_107d4 = 0;
    tls_0.field_10750 = 0;
    tls_0.usingSweepData = PogoUsingSweepDataOrPGCSpaceOverflowed.value;
    tls_0.field_10764 = 0;
    tls_0.field_107e0 = 0;
    tls_0.field_1075c = 0;
    tls_0.field_107e4 = 0;
    tls_0.field_10800 = 0;
    tls_0.field_10758 = 0;
    tls_0.field_10754 = 0;
    tls_0.field_10810 = 0;
    tls_0.field_107f0 = 0;
    tls_0.field_108b4 = 0;
    tls_0.field_10770 = 0;
    tls_0.field_107f4 = 0;
    tls_0.notProfiled = 0;
    tls_0.callsite->field_1c = 0;
    tls_0.callsite->field_20 = 0;
    LogCompiling(und_name_aux(symbol, 0, 1), symbol->name, symbol->module);

    if (symbol->flags_ae & SYM_NO_POGO) {
        if (~symbol->flags_ae & SYM_400)
            PogoPrint(LOG_ALL, "ERR:\t%s was not profiled; Pogo disabled\n", und_name_aux(symbol, 0, 1));
        if (WpaBUPass.value)
            symbol->node->flags_fc |= CGN_NO_DECISIONS;
        tls_0.mode = 0;
        return;
    }
    tls_0.mode = PogoMasterFlag.value;
    if (tls_0.mode == 1) {
        if (Ltcg.value)
            PogoDbSetLogicalModule(tls_0.module->database);
        PogoDbStartNewFunction();
        return;
    }
    if (!PogoLocateFunction(symbol, 0, symbol->module)) {
        if (Ltcg.value || !(symbol->node->flags_fc & CGN_800)) {
            symbol->node->flags_fc |= CGN_NO_DECISIONS;
            tls_0.notProfiled = 1;
            PogoPrint(LOG_ALL, "ERR:\t%s was not profiled; Pogo disabled\n", und_name_aux(symbol, 0, 1));
        }
        tls_0.mode = 0;
        return;
    }
    if (!NoCodeGenPass.value) {
        PGDFunctionFlags flags;
        flags.all = tls_0.profile->flags;
        tls_0.optimizeSpeed = flags.speed;
    }
    PogoPrint(LOG_ALL, "OPT:\tOptimizing for %s\n", tls_0.optimizeSpeed ? "Speed" : "Size");
    tls_0.linkOrder = tls_0.profile->linkOrder;
    if (Ltcg.value && WpaTDPass.value)
        PogoPrint(LOG_ALL, "OPT:\tLink order %d\n", tls_0.linkOrder);
    if (symbol->flags_ae & SYM_NOT_PROBED) {
        PogoPrint(LOG_ALL, "WRN:\t%s was not probed; Pogo disabled\n", und_name_aux(symbol, 0, 1));
        tls_0.mode = 0;
    }
}
