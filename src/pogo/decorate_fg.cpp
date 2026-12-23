// The first pass of Pogo over a function: puts the probes in, or reads its profile and leaves the function alone if
// there is none that fits.
enum TyBaseType { TY_6 = 6 };
enum TyFEAlign { ALIGN_NONE = 0 };
class TupleType {
    unsigned bits;
    void Init(TyBaseType, unsigned short size, TyFEAlign);
public:
    TupleType(TyBaseType type, unsigned short size) { Init(type, size, ALIGN_NONE); }
    TupleType(const TupleType &other) : bits(other.bits) {}
};
enum { KIND_ENTRY = 0x17 };
class Tuple {
public:
    char field_0[0x20];
    unsigned short line;                                // 0x20

    static Tuple *FindNext(Tuple *, unsigned char kind);
};
struct tagSYM {
    char field_0[0xa];
    unsigned char flags_a;                              // 0xa
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xc7];
    int pogoFunctionId;                                 // 0xc7
    char field_cb[0xfc - 0xcb];
    unsigned flags_fc;                                  // 0xfc
};
struct tagSYMBOL {
    int field_0;
    char *name;                                         // 0x4
    char field_8[0x58 - 8];
    tagCALLGRAPHNODE *node;                             // 0x58
    char field_5c[0xae - 0x5c];
    unsigned flags_ae;                                  // 0xae
};
#pragma pack(pop)
enum { CGN_HAS_PROFILE = 0x2000 };
enum { SYM_NOT_PROBED = 0x800 };
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                       // 0x1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x0
    int field_4;
    tagFLOWGRAPH *graph;                                // 0x8
    int field_c[0xf];
    unsigned firstLine;                                 // 0x48
    int field_4c[0x26];
    unsigned flags;                                     // 0xe4
};
enum { FUNC_PROBED = 0x4000 };
struct tagPOGOCALLSITE {
    int field_0;
    tagFUNC *function;                                  // 0x4
    int field_8[3];
    int functionId;                                     // 0x14
    int field_18[3];
    unsigned short idCount;                             // 0x24
    unsigned short field_26;
    unsigned short field_28;
    unsigned short field_2a[3];
    unsigned short ownIdCount;                          // 0x30: before anything is inlined
    unsigned short field_32;
};

template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoDiagnose;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;     // 1: instrument, 2: optimise with a profile
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoPGDName;

struct ThreadBlock {
    char field_0[0xdcb0];
    unsigned fileLine;                                  // 0xdcb0: line of the tuple at work, from the file's start
    int field_dcb4[2];
    unsigned line;                                      // 0xdcbc: the same line, from the function's
    char field_dcc0[0xdcf4 - 0xdcc0];
    int globalOptimizations;                            // 0xdcf4
    char field_dcf8[0x1073c - 0xdcf8];
    int mode;                                           // 0x1073c: PogoMasterFlag, or 0 for a function Pogo leaves alone
    int field_10740;
    int countsOnly;                                     // 0x10744
    char field_10748[0x107c0 - 0x10748];
    tagPOGOCALLSITE *callsite;                          // 0x107c0
    char field_107c4[0x107d8 - 0x107c4];
    int branchesSplit;                                  // 0x107d8
    char field_107dc[0x107e8 - 0x107dc];
    tagSYM *pathSum;                                    // 0x107e8: the variable the path probes add up
    char field_107ec[0x10808 - 0x107ec];
    int notProfiled;                                    // 0x10808
    int decorated;                                      // 0x1080c
};
extern __declspec(thread) ThreadBlock tls_0;

extern "C" __declspec(dllimport) int __cdecl printf(const char *, ...);
extern "C" __declspec(dllimport) void __stdcall PogoDbWriteFunctionChecksum(long);
char *und_name_aux(tagSYMBOL *, int, int);
unsigned short *und_namew(tagSYMBOL *, int);
void __cdecl warning(unsigned level, int number, ...);
int __cdecl PogoPrint(int, const char *, ...);
tagSYM *SymMakeTmpVar(TupleType);
void SymPromoteTmpvar(tagSYM *, int);
void PogoAnnotateTuples(tagFUNC *);
void PogoEarlyBailout(tagFUNC *);
void PogoExpandValueProbes(tagFUNC *);
long PogoFgComputeChecksum(tagFUNC *);
int PogoGetProfileCount(unsigned id, __int64 *count);
int PogoNeedPathProfile(tagFUNC *);
void PogoProbedTupleMismatch(tagFUNC *);
int PogoReadCounts(tagFUNC *);
int PogoReadFG(tagFUNC *);
void PogoRemoveIllegalTuples(tagFUNC *);
void PogoRemoveProbes(tagFUNC *);
enum { LOG_ALL = 0x7f };

static __forceinline unsigned short Read_line(Tuple *t)
{
    unsigned short line = t->line;
    __assume(line <= 0xffff);
    return line;
}
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_0.line = Read_line(t);
    if (Read_line(t))
        tls_0.fileLine = Read_line(t) + func->firstLine;
}

static __forceinline int Mode()
{
    ThreadBlock *block = &tls_0;
    __assume(block != 0);
    return block->mode;
}

// @ 0x10203650 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?PogoReadCounts@@YIHPAUtagFUNC@@@Z dead=0
void PogoDecorateFG(tagFUNC *func)
{
    if (tls_0.notProfiled) {
        SetLine(func, Tuple::FindNext(func->graph->first->first, KIND_ENTRY));
        if (FPogoDiagnose.value && !NoCodeGenPass.value)
            printf("Former C4952: '%s' : no profile data found in program database '%ws'.\n", func->symbol->name,
                   PogoPGDName.value);
    }
    if ((!tls_0.globalOptimizations || FWvmSafe.value) && Mode() == 2) {
        PogoPrint(LOG_ALL, "ERR:\t%s has global optimizations turned off; Pogo defeated\n",
                  und_name_aux(func->symbol, 0, 1));
        tls_0.mode = 0;
    }
    if (!Mode()) {
        PogoEarlyBailout(func);
        return;
    }
    if (Mode() == 2) {
        tls_0.callsite->function = func;
        tagCALLGRAPHNODE *node = func->symbol->node;
        tls_0.callsite->functionId = node->pogoFunctionId;
        if (!(node->flags_fc & CGN_HAS_PROFILE)) {
            tls_0.mode = 0;
            PogoEarlyBailout(func);
            return;
        }
    }

    tls_0.branchesSplit = 0;
    PogoAnnotateTuples(func);
    if (Mode() == 1) {
        PogoDbWriteFunctionChecksum(PogoFgComputeChecksum(func));
        PogoExpandValueProbes(func);
        tls_0.callsite->ownIdCount = tls_0.callsite->idCount;
        tls_0.callsite->field_32 = tls_0.callsite->field_28;
        if (!(func->symbol->flags_ae & SYM_NOT_PROBED))
            func->flags |= FUNC_PROBED;
        if (PogoNeedPathProfile(func)) {
            tls_0.pathSum = SymMakeTmpVar(TupleType(TY_6, 8));
            tls_0.pathSum->flags_a |= 4;
            SymPromoteTmpvar(tls_0.pathSum, 0);
        } else {
            tls_0.pathSum = 0;
        }
    } else if (Mode() && PogoReadFG(func)) {
        if (!PogoReadCounts(func)) {
            PogoProbedTupleMismatch(func);
            return;
        }
        PogoExpandValueProbes(func);
        __int64 count;
        if (!PogoGetProfileCount(0, &count)) {
            if (!NoCodeGenPass.value) {
                warning(1, 0x3c3, und_namew(func->symbol, 0));
                PogoPrint(LOG_ALL, "ERR:\t%s was not probed; Pogo disabled\n", und_name_aux(func->symbol, 0, 1));
            }
            tls_0.mode = 0;
            PogoRemoveProbes(func);
        } else if (!tls_0.globalOptimizations || FWvmSafe.value) {
            tls_0.countsOnly = 1;
        }
    } else {
        if (PogoMasterFlag.value == 1) {
            warning(4, 0x3c0, und_namew(func->symbol, 0));
            PogoPrint(LOG_ALL, "INF:\t%s won't be profiled (too big)\n", und_name_aux(func->symbol, 0, 1));
        } else {
            tagCALLGRAPHNODE *node = func->symbol->node;
            if (node->flags_fc & CGN_HAS_PROFILE)
                node->flags_fc &= ~CGN_HAS_PROFILE;
            if (FPogoDiagnose.value && !NoCodeGenPass.value)
                printf("Former C4951: '%s' has been edited since profile data was collected, function profile data not used.\n",
                       func->symbol->name);
            PogoPrint(LOG_ALL, "ERR:\t%s has been edited; Pogo disabled\n", und_name_aux(func->symbol, 0, 1));
        }
        tls_0.mode = 0;
        PogoExpandValueProbes(func);
        PogoRemoveProbes(func);
    }
    PogoRemoveIllegalTuples(func);
    tls_0.decorated = 1;
}
