// The lowering stage of code generation: runs the mid-level passes of one
// function, aborting at pass boundaries when the build is being stopped.

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(int);

struct tagMOD {
    char field_0[0x398];
    unsigned flags;             // 0x398
};

struct ThreadState {
    char field_0[0x850];
    tagMOD *module;             // 0x850
    char field_854[0xd468];
    int pass;                   // 0xdcbc
    char field_dcc0[0x34];
    int globalOpt;              // 0xdcf4
    char field_dcf8[0x4c];
    int field_dd44;             // 0xdd44
    char field_dd48[0xef0];
    int field_ec38;             // 0xec38
    char field_ec3c[0x9a4];
    int field_f5e0;             // 0xf5e0
    char field_f5e4[0xf4];
    char field_f6d8;            // 0xf6d8
    char field_f6d9[0x2d1b];
    int field_123f4;            // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;

struct tagSYMBOL;
struct tagFUNC {
    tagSYMBOL *symbol;          // 0x00
    char field_4[0xe0];
    unsigned flags;             // 0xe4
};

extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

void dop2_InsertProfileProbes(tagFUNC *);
void BGIInsertChecks(tagFUNC *);
void MscConvertVolatileOps(tagFUNC *);
void AddrModes(tagFUNC *);
void VECT_CgTranslateToMachineDependent(tagFUNC *);
void MscTrackParameterAndFunctionUsage(tagFUNC *);
void MscPreLowerPeeps(tagFUNC *);
void FgInsertPragmas(tagFUNC *);
void Lower(tagFUNC *);
void LoProcessFormalParams(tagFUNC *);
int SSGetEEAlwaysPartialInline(tagSYMBOL *);
void InlCollectInfo(tagFUNC *);
void FgReturnValueMerge(tagFUNC *);
void MscSetDeadParamMap(tagFUNC *);
void GSRecordVulnerableParameters(tagFUNC *);
void MscVolatileCleanup(tagFUNC *);
void MscCleanupParameterAppearances(tagFUNC *);
void GCPropogateGCRefs(tagFUNC *);
void WvmCodegen(tagFUNC *);

// @ 0x100971a0 open 68% layout: pass-driver guard nesting round FWvmSafe / globalOpt / 123f4 guessed from out-of-line block targets; block order is profile-driven
int __fastcall dop2_Codegen(tagFUNC *f)
{
    if (tls_0.module->flags & 0x78000000) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.pass = 0;
        BGIInsertChecks(f);
        tls_0.pass = 0;
    }
    if (!tls_0.globalOpt || FWvmSafe.value)
        dop2_InsertProfileProbes(f);
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.pass = 0;
    MscConvertVolatileOps(f);
    tls_0.pass = 0;
    tls_0.field_dd44 = 1;
    if (tls_0.globalOpt) {
        if (tls_0.field_123f4) {
            if (AbortInProgress)
                ExitPass(0x80);
            tls_0.pass = 0;
            if (!SSGetEEAlwaysPartialInline(f->symbol))
                InlCollectInfo(f);
            tls_0.pass = 0;
        }
        if (!FWvmSafe.value) {
            if (AbortInProgress)
                ExitPass(0x80);
            tls_0.pass = 0;
            AddrModes(f);
            tls_0.pass = 0;
        }
    }
    if (!(f->flags & 0x4000000)) {
        if (tls_0.globalOpt && !FWvmSafe.value) {
            if (AbortInProgress)
                ExitPass(0x80);
            tls_0.pass = 0;
            FgReturnValueMerge(f);
            tls_0.pass = 0;
        }
        if (tls_0.globalOpt) {
            if (!FWvmSafe.value) {
                if (AbortInProgress)
                    ExitPass(0x80);
                tls_0.pass = 0;
                if (!SSGetEEAlwaysPartialInline(f->symbol))
                    MscSetDeadParamMap(f);
                tls_0.pass = 0;
            }
            if (tls_0.globalOpt && !FWvmSafe.value) {
                if (AbortInProgress)
                    ExitPass(0x80);
                tls_0.pass = 0;
                GSRecordVulnerableParameters(f);
                tls_0.pass = 0;
            }
        }
        tls_0.field_f6d8 = 0;
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.pass = 0;
        VECT_CgTranslateToMachineDependent(f);
        tls_0.pass = 0;
    }
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.pass = 0;
    tls_0.field_f5e0 = 0;
    MscTrackParameterAndFunctionUsage(f);
    if (tls_0.field_f5e0)
        MscCleanupParameterAppearances(f);
    tls_0.pass = 0;
    if (tls_0.globalOpt && !FWvmSafe.value) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.pass = 0;
        MscPreLowerPeeps(f);
        tls_0.pass = 0;
    }
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.pass = 0;
    FgInsertPragmas(f);
    Lower(f);
    if (tls_0.field_ec38)
        MscVolatileCleanup(f);
    tls_0.pass = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.pass = 0;
    LoProcessFormalParams(f);
    return 0;
}

