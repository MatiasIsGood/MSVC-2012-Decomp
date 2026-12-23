// EncEmitFunc: the back end's tail for one function - per-funclet passes, then object emission.
struct tagSYMBOL;
struct tagFUNC;
struct Handler {
    unsigned field_0;
    int kind;           // +4
    char field_8[0x40];
    tagFUNC *func;      // +0x48
};
struct HandlerList {
    Handler *handler;
    HandlerList *next;
};
struct tagFUNC {
    tagSYMBOL *symbol;          // +0
    char field_4[0x2c];
    HandlerList *handlers;      // +0x30
    char field_34[0xb0];
    unsigned flags_e4;          // +0xe4
    unsigned flags;             // +0xe8
};
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void EmitSymbols();
    static void CreateEHTables(tagFUNC *);
};
extern AccessControlled<void (__fastcall *)(tagSYMBOL *, int), ValidateNoWorkerWrite> obj_initfunc;
extern AccessControlled<void (__fastcall *)(), ValidateNoWorkerWrite> obj_startcode, obj_stopcode;
extern AccessControlled<void (__fastcall *)(tagFUNC *), ValidateNoWorkerWrite> dbg_entry;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) int tls_123f4;

void __fastcall PogoPrepEncode(tagFUNC *);
void __fastcall RgnMdCompleteFunclets(tagFUNC *);
void LiMdFuncInit(tagFUNC *);
void initMD();
void __fastcall EncExpandLateIntrins(tagFUNC *);
void __fastcall EncCondCodes(tagFUNC *);
void __fastcall EncMainstreamAsm(tagFUNC *);
void __fastcall EncProcessSymbols(tagFUNC *);
void __fastcall SymSetOffsets(tagFUNC *);
void __fastcall WvmOptimizeOpcodes(tagFUNC *);
void __fastcall MdmEnsureFuncHotPatchable(tagFUNC *);
void EncMarkFuncsFirstInSegment(tagFUNC *);
void __fastcall MdPrepAdjustBranchLength(tagFUNC *);
void __fastcall WvmMdPrepAdjustBranchLength(tagFUNC *);
unsigned __fastcall EncSetOffsets(tagFUNC *, unsigned char, unsigned char);
void __fastcall EncLengthenBranches(tagFUNC *);
void __fastcall UWCreateUnwindInfo(tagFUNC *);
void __fastcall Encode(tagFUNC *);
void LiListFunction(tagFUNC *);
void __fastcall EncEmitFuncDelayedEmit(tagFUNC *);

// Walk the function's exception states to the next funclet, stopping at a funclet region.
#define NEXT_FUNCLET(stage)                                                     \
    do {                                                                        \
        tls_dccc = func;                                                        \
        stage;                                                                  \
        do {                                                                    \
            if (func == f)                                                      \
                func = 0;                                                       \
            else                                                                \
                entry = entry->next;                                            \
            if (tls_123f4 || !entry)                                            \
                break;                                                          \
            int kind = entry->handler->kind;                                     \
            if (kind == 7 || kind == 8 || kind == 6 || kind == 5)                \
                break;                                                          \
        } while (true);                                                         \
        func = entry && !tls_123f4 ? entry->handler->func : 0;                   \
    } while (func)

// @ 0x1011b9b0 open 79% layout: profile block order and loop rotation; LTCG drops dead arguments (LiMdFuncInit, EncSetOffsets' third); frame align on is forceable
void __fastcall EncEmitFunc(tagFUNC *f)
{
    tagFUNC *func;
    HandlerList *entry;
    tagFUNC *saved;

    func = f;
    if (f->flags_e4 & 0x80000)
        func = 0;
    PogoPrepEncode(f);
    RgnMdCompleteFunclets(f);
    saved = tls_dccc;
    entry = f->handlers;
    func = f;
    NEXT_FUNCLET({
        LiMdFuncInit(func);
        initMD();
        if (func->flags & 4)
            EncExpandLateIntrins(func);
        EncCondCodes(func);
        if (func->flags_e4 & 0x40)
            EncMainstreamAsm(func);
    });
    tls_dccc = saved;
    entry = f->handlers;
    func = f;
    NEXT_FUNCLET(EncProcessSymbols(func));
    tls_dccc = saved;
    SymSetOffsets(f);
    if (tls_123f4)
        WvmOptimizeOpcodes(f);
    MdmEnsureFuncHotPatchable(f);
    EncMarkFuncsFirstInSegment(f);
    entry = f->handlers;
    func = f;
    NEXT_FUNCLET({
        if (tls_123f4)
            WvmMdPrepAdjustBranchLength(func);
        else
            MdPrepAdjustBranchLength(func);
        EncSetOffsets(func, 0, 0);
        EncLengthenBranches(func);
    });
    tls_dccc = saved;
    entry = f->handlers;
    func = f;
    NEXT_FUNCLET(EncSetOffsets(func, 1, 0));
    tls_dccc = saved;
    UWCreateUnwindInfo(f);
    entry = f->handlers;
    func = f;
    NEXT_FUNCLET({
        obj_initfunc.value(func->symbol, 0);
        if (!(func->flags_e4 & 0x80000)) {
            if (SymbolEmission::DeferSymbolEmission.value) {
                obj_startcode.value();
                Encode(func);
                obj_stopcode.value();
                LiListFunction(func);
                dbg_entry.value(func);
            } else {
                SymbolEmission::EmitSymbols();
            }
        }
    });
    tls_dccc = saved;
    EncEmitFuncDelayedEmit(f);
}
