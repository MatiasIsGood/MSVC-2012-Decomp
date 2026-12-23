// @ 0x10092120 forced 0,2,3,4,6,7,8,11,13,15,16,19,22,24,26,28,5,20,21,17,18,25/1,9,10,12,14,23,27
// dop2_CodegenUpdate: register assignment, frame layout and entry/exit code (main.obj).
struct tagFUNC;
struct tagSYM;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern __declspec(thread) int tls_dcbc, tls_dcf4, tls_1073c;
extern __declspec(thread) unsigned char tls_f6d8;
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor, UseLinScan, FWvmSafe;

struct tagSYM { char field_0[0x20]; unsigned flags; };
struct tagFUNC {
    tagSYM *symbol;
    char field_4[0x48];
    unsigned field_4c;
    char field_50[0xc];
    unsigned char frameFlags;
    char field_5d[0x87];
    unsigned flags;
};

void __fastcall LinScanRegAlloc(tagFUNC *);
void __fastcall NColor(tagFUNC *);
void __fastcall RegSimpleAssignBody(tagFUNC *);
void __fastcall StkSetStackAlignment(tagFUNC *);
void __fastcall MdmSetFramePointerRegs(tagFUNC *);
void __fastcall MdmInitParamShadowUsage(tagFUNC *);
void __fastcall RgnMdInitializeUWHelper(tagFUNC *);
void __fastcall MdmCalculateFrameInfo(tagFUNC *);
void __fastcall MdmInsertEntryExit(tagFUNC *);

class StackPack {
public:
    StackPack() : elements(0), field_24(0) { }
protected:
    void StkStackAlloc(tagFUNC *);
    friend void __fastcall dop2_CodegenUpdate(tagFUNC *);
    char field_0[0x20];
    void *elements;
    int field_24;
    char field_28[0xc];
};

void __fastcall dop2_CodegenUpdate(tagFUNC *func)
{
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    if (!UseNewColor.value || tls_f6d8)
        RegSimpleAssignBody(func);
    else if (!tls_dcf4 || FWvmSafe.value) {
        if (!UseLinScan.value || tls_1073c == 1)
            NColor(func);
        else
            LinScanRegAlloc(func);
    }
    tls_dcbc = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    StkSetStackAlignment(func);
    if (!(func->frameFlags & 1) || (func->symbol->flags & 0x400)) {
        func->frameFlags &= ~1;
        func->field_4c = 0x10;
    }
    MdmSetFramePointerRegs(func);
    tls_dcbc = 0;
    if (func->flags & 0xa00000) {
        if (!(func->flags & 0x80000))
            RgnMdInitializeUWHelper(func);
    }
    if (tls_dcf4 && !FWvmSafe.value)
        MdmInitParamShadowUsage(func);
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    {
        StackPack pack;
        pack.StkStackAlloc(func);
    }
    tls_dcbc = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    MdmCalculateFrameInfo(func);
    tls_dcbc = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    MdmInsertEntryExit(func);
    tls_dcbc = 0;
}
