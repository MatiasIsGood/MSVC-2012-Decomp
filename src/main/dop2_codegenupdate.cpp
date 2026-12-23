// Runs register allocation, frame layout and stack allocation for a function, stopping when the compile is aborted.
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
struct tagSYM;
struct tagBV;
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x48];
    int alignment;
    char field_50[0xc];
    unsigned char ownAlignment : 1;
    unsigned char field_5c_1 : 7;
    char field_5d[0x87];
    unsigned flags;
};
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor;
extern AccessControlled<int, ValidateNoWorkerWrite> UseLinScan;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern volatile long AbortInProgress;
struct ThreadState {
    char field_0[0xdcbc];
    int line;
    char field_dcc0[0x34];
    int field_dcf4;
    char field_dcf8[0x19e0];
    unsigned char field_f6d8;
    char field_f6d9[0x1063];
    int field_1073c;
};
extern __declspec(thread) ThreadState tls_0;
extern "C" void __fastcall ExitPass(unsigned long);
void LinScanRegAlloc(tagFUNC *);
void NColor(tagFUNC *);
void RegSimpleAssignBody(tagFUNC *);
void StkSetStackAlignment(tagFUNC *);
void MdmSetFramePointerRegs(tagFUNC *);
void RgnMdInitializeUWHelper(tagFUNC *);
void MdmInitParamShadowUsage(tagFUNC *);
void MdmCalculateFrameInfo(tagFUNC *);
void MdmInsertEntryExit(tagFUNC *);
class StackPack {
    void *field_0, *colors;
    int elementCount;
    tagBV **interference;
    tagSYM *temps;
    unsigned char skipLiveness;
    char field_15[7];
    int field_1c;
    tagSYM **elements;
    int field_24, colorCount, tempCount, field_30;
public:
    StackPack() : elements(0), field_24(0) {}
protected:
    void StkStackAlloc(tagFUNC *);
    friend void dop2_CodegenUpdate(tagFUNC *);
};
static __forceinline void CheckAbort()
{
    if (AbortInProgress)
        ExitPass(0x80);
    tls_0.line = 0;
}
// @ 0x10092120 forced 0,2,3,4,6,7,8,11,13,15,16,19,22,24,26,28,5,20,21,17,18,25/1,9,10,12,14,23,27
void dop2_CodegenUpdate(tagFUNC *func)
{
    CheckAbort();
    if (UseNewColor.value && !tls_0.field_f6d8) {
        if (!tls_0.field_dcf4 || FWvmSafe.value) {
            if (UseLinScan.value && tls_0.field_1073c != 1)
                LinScanRegAlloc(func);
            else
                NColor(func);
        }
    } else
        RegSimpleAssignBody(func);
    tls_0.line = 0;
    CheckAbort();
    StkSetStackAlignment(func);
    if (!func->ownAlignment || func->symbol->flags & 0x400) {
        func->ownAlignment = 0;
        func->alignment = 0x10;
    }
    MdmSetFramePointerRegs(func);
    tls_0.line = 0;
    if ((func->flags & 0xa00000) && !(func->flags & 0x80000))
        RgnMdInitializeUWHelper(func);
    if (tls_0.field_dcf4 && !FWvmSafe.value)
        MdmInitParamShadowUsage(func);
    CheckAbort();
    StackPack pack;
    pack.StkStackAlloc(func);
    tls_0.line = 0;
    CheckAbort();
    MdmCalculateFrameInfo(func);
    tls_0.line = 0;
    CheckAbort();
    MdmInsertEntryExit(func);
    tls_0.line = 0;
}
