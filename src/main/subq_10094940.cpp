// main.obj: read the function body (native IL, managed IL or an outlined copy) and canonicalize it.
#include "tuple.h"

struct tagSYMBOL {
    char field_0[0xb2];
    void *outlined;                                    // 0xb2
};
struct tagMOD {
    char field_0[0x388];
    unsigned flags444;                                 // 0x388
    char field_38c[0x398 - 0x38c];
    unsigned flags454;                                 // 0x398
};
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC {
    void *field_0;                                     // 0x00
    char field_4[4];
    tagBLOCK *blocks;                                  // 0x08
    char field_c[0xc];
    tagSYMBOL *symtab;                                 // 0x18
    char field_1c[0xe4 - 0x1c];
    unsigned flags;                                    // 0xe4
    unsigned flags2;                                   // 0xe8
};
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(int);
extern __declspec(thread) tagSYMBOL *tls_dd24;           // Entry
extern __declspec(thread) tagMOD *tls_850;              // Module
extern __declspec(thread) int tls_dcbc;                 // LineOffset / pass
extern __declspec(thread) tagFUNC *tls_dccc;            // Function
extern __declspec(thread) tagSYMBOL *tls_f704;          // Symtab
extern __declspec(thread) int tls_db28;                 // BottomOpt
extern __declspec(thread) int tls_dc50;
extern __declspec(thread) int tls_dcf4;                 // Globopt_flag
extern __declspec(thread) int tls_dd00;                 // DontRemoveCalls
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_dd2c;
extern __declspec(thread) int tls_1073c;                // PogoFlag
extern AccessControlled<int, ValidateNoWorkerWrite> MSILLowered, MSILLoweredReader, NoCodeGenPass;

void WvmInitFuncFlags(tagSYMBOL *);
tagFUNC *RdrReadProc(tagSYMBOL *);
tagFUNC *MSILReadProc(tagMOD *, tagSYMBOL *);
tagFUNC *OtlRetrieveOutlinedProc(tagSYMBOL *);
int WvmCheckFunc(tagFUNC *);
void MscUpdateMnUnmRatio(tagFUNC *);
int OmpTransform(tagFUNC *);
void MscRVOProcessFunc(tagFUNC *);
void MscRVOCleanup(tagFUNC *);
void init_ehinfo();
void preprocess_EH(tagFUNC *, int);
void CxxEH_canons(tagFUNC *, int);
void postprocess_CxxEH(tagFUNC *, int);
void canon_SEH(tagFUNC *);
void FgCppDestructorMerge(tagFUNC *);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
void FgNumberBlocksHelper(tagBLOCK *, void *, int);
void FgFreeExistingGraph(tagFUNC *);
int MscCheckAsm(tagFUNC *);
int MscIsAsmOnly(tagFUNC *);
void warning(int, int);

// @ 0x10094940 open 59% layout: the profile moved the rare blocks cold and the whole hot body is ordered around them, so the plain build's block order and register choices differ; the middle (EH canonicalization, flow-graph rebuild) is reconstructed from the 2005 reference and the 2012 calls
tagFUNC *__fastcall dop2_GetInitialTuples(void)
{
    tagFUNC *f;

    WvmInitFuncFlags(tls_dd24);
    MSILLowered.value = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    if (!tls_dd24->outlined || !((int *)tls_dd24->outlined)[1]) {
        if (!(tls_850->flags444 & 4))
            f = RdrReadProc(tls_dd24);
        else {
            MSILLowered.value = MSILLoweredReader.value;
            f = MSILReadProc(tls_850, tls_dd24);
        }
    } else {
        f = OtlRetrieveOutlinedProc(tls_dd24);
    }
    if ((tls_850->flags454 & 2) && !WvmCheckFunc(f))
        return 0;
    if (f->flags2 & 0x800000) {
        if (f->flags2 & 0x20000000) {
            if (!NoCodeGenPass.value)
                return 0;
            if (!(*(unsigned *)((char *)f->field_0 + 0x3b) & 0x400))
                f->flags2 &= ~0x400000;
        }
    }
    tls_dccc = f;
    tls_dcbc = 0;
    tls_f704 = f->symtab;
    if ((f->flags >> 16) & 1) {
        tls_db28 = 0;
        tls_dcf4 = 0;
    }
    if (!NoCodeGenPass.value) {
        MscUpdateMnUnmRatio(f);
        if (f->flags2 & 0x400000) {
            if (AbortInProgress)
                ExitPass(0x80);
            tls_dcbc = 0;
            if (OmpTransform(f)) {
                tls_dcbc = 0;
                return 0;
            }
            tls_dcbc = 0;
        }
    }
    tls_db28 = 0;
    if (tls_1073c) {
        tls_dd2c = 1;
    } else {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_dd2c = 0;
    }
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    MscRVOProcessFunc(f);
    MscRVOCleanup(f);
    tls_dcbc = 0;
    if (!(f->flags & 0x1800000)) {
        if (!(f->flags & 0x4000000)) {
            if (!tls_1073c && tls_dcf4 && !FWvmSafe.value) {
                if (!(f->flags & 0x40)) {
                    FgBuildFlowGraphMinimal(f, false);
                    FgNumberBlocksHelper(f->blocks, f->field_0, 1);
                    if (tls_dc50 < 0x9c40)
                        FgFreeExistingGraph(f);
                }
            }
        }
        return f;
    }
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    tls_db28 = 0;
    init_ehinfo();
    preprocess_EH(f, 0);
    CxxEH_canons(f, 0);
    postprocess_CxxEH(f, 0);
    tls_dcbc = 0;
    if (tls_dcf4 && !FWvmSafe.value) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_dcbc = 0;
        FgCppDestructorMerge(f);
        tls_dcbc = 0;
    }
    if (tls_dcf4 && !FWvmSafe.value && !(f->flags & 0x40)) {
        FgBuildFlowGraphMinimal(f, false);
        FgNumberBlocksHelper(f->blocks, f->field_0, 1);
        if (tls_dc50 < 0x9c40)
            FgFreeExistingGraph(f);
    }
    if (tls_dcf4 && !FWvmSafe.value && MscCheckAsm(f)) {
        if (!MscIsAsmOnly(f))
            warning(4, 0x2e4);
        tls_dd00 = 1;
        tls_dcf4 = 0;
    }
    return f;
}
