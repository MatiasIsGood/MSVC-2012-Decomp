// The last passes over a function before it is encoded: Pogo/MD fixups, lowerings, EH and encode.
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
struct tagCALLGRAPHNODE;
struct tagMOD;
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;             // 0x20
};
struct tagFUNC {
    tagSYMBOL *symbol;          // 0
    char field_4[0xe0];
    unsigned flags;             // 0xe4
    unsigned field_e8;
};
struct tagMOD {
    char field_0[0x394];
    unsigned flags_394;         // 0x394
};
// The compiler's per-thread state, at the offsets the original reads.
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;             // 0x850
    char field_854[0xdcbc - 0x854];
    int pass;                   // 0xdcbc
    char field_dcc0[0xdcf4 - 0xdcc0];
    int field_dcf4;             // 0xdcf4
    char field_dcf8[0xdd00 - 0xdcf8];
    int field_dd00;             // 0xdd00
    char field_dd04[0x1073c - 0xdd04];
    int profile;                // 0x1073c: profile state, 2 on the pogo path
    char field_10740[0x123f4 - 0x10740];
    int wvm;                    // 0x123f4: set for a WVM function
};
extern __declspec(thread) ThreadState tls_0;

extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

void FgLowerSwitches(tagFUNC *);
void MdmInsertProfileCode(tagFUNC *);
void MscRecordInterProcRegInfo(tagFUNC *);
void MdmEnsureNotIllegalEnd(tagFUNC *);
void EncEmitFunc(tagFUNC *);
void PogoMarkHotColdLabels(tagFUNC *);
void PogoLowerProbes(tagFUNC *);
void PogoRecordDynInstr(tagFUNC *);
void PogoMdFixFalseEpilogues(tagFUNC *);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
void EhSetEhStates(tagFUNC *);
void RgnMdFindFunclets(tagFUNC *);
void FgDoLateFlowOpts(tagFUNC *, int);
void RgnMdPadEh(tagFUNC *);
void RgnDeadRegionElimination(tagFUNC *);

// The start of a back-end pass: stop if the build is being aborted.
static __forceinline void BeginPass()
{
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.pass = 0;
}
static __forceinline void EndPass()
{
    tls_0.pass = 0;
}

// @ 0x1011b150 open 74% layout: profiled split function, block order not reconstructed; guard/pass structure around the EH and Pogo dispatch still differs
void __fastcall dop2_EncodeAndRelated(tagFUNC *func)
{
    if (!(func->flags & 0x80000)) {
        if (tls_0.profile == 2) {
            BeginPass();
            PogoMarkHotColdLabels(func);
            EndPass();
        }
    }
    if (tls_0.profile != 0) {
        if (!(func->flags & 0x80000)) {
            if (tls_0.profile == 1) {
                BeginPass();
                PogoLowerProbes(func);
                EndPass();
            } else {
                PogoRecordDynInstr(func);
            }
        }
    }
    if (tls_0.profile == 2)
        PogoMdFixFalseEpilogues(func);
    BeginPass();
    FgLowerSwitches(func);
    EndPass();
    if (tls_0.module->flags_394 & 0x380000) {
        BeginPass();
        MdmInsertProfileCode(func);
        EndPass();
    }
    if (CGnodes.value && !tls_0.field_dd00) {
        BeginPass();
        MscRecordInterProcRegInfo(func);
        EndPass();
    }
    if (!FWvmSafe.value)
        MdmEnsureNotIllegalEnd(func);
    if (!(func->symbol->flags & 0x400) && tls_0.profile != 2) {
        BeginPass();
        EncEmitFunc(func);
    }
    if (tls_0.wvm == 0 && (func->flags & 0x5a00000)) {
        if (tls_0.field_dcf4 && !FWvmSafe.value) {
            BeginPass();
            RgnDeadRegionElimination(func);
            EndPass();
        }
        if (!(func->flags & 0x80000)) {
            FgBuildFlowGraphMinimal(func, false);
            if (func->flags & 0xa00000) {
                BeginPass();
                EhSetEhStates(func);
                EndPass();
            }
            BeginPass();
            RgnMdFindFunclets(func);
            EndPass();
        }
        BeginPass();
        FgDoLateFlowOpts(func, 0);
        EndPass();
        BeginPass();
        RgnMdPadEh(func);
        EndPass();
    }
}
