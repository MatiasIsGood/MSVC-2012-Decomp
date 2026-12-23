// Main continuation: read the global IL, then run the back end over every function.
struct tagMOD {
    tagMOD *next;            // 0x00
    void *field_4;           // 0x04: module name
    void *field_8;           // 0x08: object name
    char field_c[0x248];
    int field_254;           // 0x254
    int field_258;           // 0x258
    char field_25c[0x48];
    void *field_2a4;         // 0x2a4: pch
    char field_2a8[8];
    int field_2b0;           // 0x2b0
    char field_2b4[0x20];
    unsigned short *field_2d4; // 0x2d4: listing name
    char field_2d8[0xb0];
    unsigned field_388;      // 0x388
    char field_38c[8];
    unsigned field_394;      // 0x394
};
struct tagBUILDER;

extern __declspec(thread) tagMOD *tls_850;   // Module
extern __declspec(thread) void *tls_854;     // Modulename

extern tagMOD *ModListHead, *CompilerGeneratedModule;
extern int P2IsCOM, PogoMasterFlag, FPogoOverride, Ltcg, CilToObjPass, AbortInProgress;
extern unsigned short *Basename;
extern unsigned char DeferSymbolEmission, AllModulesSynchronousEH, OneModuleTargetsWinRT;
extern void *g_100176e0, *g_10017700;
extern tagBUILDER *builder;

void *ModGetILMap(void *map, int a, int b, int c);
void ilmap_open(unsigned short *name, void *map, void *type);
void read_gloil_header(void *map);
int __fastcall CompileTargetsClr();
void WvmInit();
void read_globsym();
void ModCheckPchTimestamp(int);
void PogoModuleInit(tagMOD *, void *);
void ExitPass(int);
void dop2();
void freemem(int);
void AddFunctionsToEnclosingAggregateTypes();
void read_initil();
void BuildTypesIfNeeded();
void ConnectVftablesWithTypes();
void DumpTypesToFile();
void ReadDevirtualizationParametersFromFile();
void DestroyIntermediateDataStructures();
void CompileTargetsWinRT();
extern "C" int __cdecl _wremove(const unsigned short *);

// @ 0x100faf20 open 54%
void __fastcall MainContReal(void)
{
    tagMOD *m;

    if ((tls_850 == 0 || !(tls_850->field_388 & 4)) && !P2IsCOM) {
        ilmap_open(Basename, (void *)g_100176e0,
                   ModGetILMap(tls_850->field_25c, tls_850->field_254, tls_850->field_258, 0));
        read_gloil_header(ModGetILMap(tls_850->field_25c, tls_850->field_254, tls_850->field_258, 0));
    }
    DeferSymbolEmission = 1;
    if (CompileTargetsClr() != 0)
        DeferSymbolEmission = 0;
    CompilerGeneratedModule = ModListHead;
    if (CilToObjPass != 0) {
        ModCheckPchTimestamp(0);
        return;
    }
    for (m = ModListHead; m; m = m->next) {
        tls_854 = m->field_4;
        if (m->field_2d4)
            _wremove(m->field_2d4);
    }
    if (PogoMasterFlag || FPogoOverride) {
        if (AbortInProgress == 0)
            ExitPass(0x80);
        PogoModuleInit(ModListHead, ModListHead->field_8);
    }
    WvmInit();
    m = ModListHead;
    if (!P2IsCOM) {
        read_globsym();
        m = ModListHead;
        tls_850 = ModListHead;
        if (!Ltcg) {
            while ((tls_850 = m) != 0) {
                tls_854 = tls_850->field_4;
                ilmap_open(0, (void *)g_10017700, ModGetILMap(tls_850->field_25c, tls_850->field_254, tls_850->field_258, 0));
                m = tls_850->next;
            }
            tls_850 = ModListHead;
        }
    }
    AllModulesSynchronousEH = 1;
    for (; (tls_850 = m) != 0; m = tls_850->next) {
        tls_854 = m->field_4;
        if (m->field_394 & 0x2000)
            AllModulesSynchronousEH = 0;
    }
    CompileTargetsWinRT();
    OneModuleTargetsWinRT = 0;
    BuildTypesIfNeeded();
    tls_850 = ModListHead;
    if (tls_850 != 0) {
        tls_854 = tls_850->field_4;
        if (tls_850->field_2b0 != 0)
            ConnectVftablesWithTypes();
        DumpTypesToFile();
        ReadDevirtualizationParametersFromFile();
        if (builder != 0)
            DestroyIntermediateDataStructures();
    } else {
        AddFunctionsToEnclosingAggregateTypes();
    }
    read_initil();
    dop2();
    freemem(0x27);
}
