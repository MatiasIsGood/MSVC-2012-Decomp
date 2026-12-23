// Whether a call to a symbol may have side effects, from its call graph summary.
class Tuple;
struct tagSYM;
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<class MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
extern __declspec(thread) char tls_0[];

class MTDependencyGraph {
public:
    char field_0[8];
    unsigned char field_8;
};

enum FPMOperation { FPM_OP_29 = 0x1d };
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation);

struct tagSYMBOL;
struct FunctionInfo;
struct tagBV { int field_0; };
struct FESYMMAP {
    struct MapEntry {
        MapEntry *next;         // 0x00
        tagSYMBOL *sym;         // 0x04
        tagSYM *beSym;          // 0x08
        union {
            unsigned pasIndex;
            struct {
                unsigned char isExpanding : 1;
                unsigned char isBottomUpSafe : 1;
            };
        };                      // 0x0c
        char field_10[4];
    };
    MapEntry *buckets[0x400];
};

class BottomUpInformation {
    char field_0[0x10];
    void *ipKilledRegsBv;           // 0x10
    void *ipNotGlobalParamsBv;      // 0x14
    void *ipReturnedParamsBv;       // 0x18
    tagBV *ipKillDerefParamsBv;     // 0x1c
    void *ipRefDerefParamsBv;       // 0x20
    void *ipParamPtrGSInfo;         // 0x24
    unsigned ipSecureParamsBv;      // 0x28
    unsigned deadParamMap;         // 0x2c
    char field_30[8];
    unsigned char ipParamPtrGSInfoCount;
    unsigned char field_39;
    unsigned char field_3a;
    unsigned char hasInfiniteLoop : 1;
    unsigned char : 7;
    bool CanReadRealValue();
    friend class Tuple;
public:
    bool get_hasNoIEEE();
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[4];
    unsigned hash;                  // 0x28
    char field_2c[8];
    unsigned char storage;          // 0x34
    char field_35[6];
    unsigned bits;                  // 0x3b
    char field_3f[0x19];
    struct FunctionInfo *info;      // 0x58
    unsigned field_5c;
};
#pragma pack(pop)

struct FunctionInfo {
    int field_0;
    tagSYMBOL *symbol;              // 0x04
    char field_8[0x48];
    BottomUpInformation bottomUp;   // 0x50
};

struct tagTLS8 {
    char field_0[0x6e4];
    int field_6e4;                  // 0x6e4
    char field_6e8[0x168];
    FESYMMAP symbols;               // 0x850
    char field_1850[0xdcf8 - 0x1850];
    int field_dcf8;                 // 0xdcf8
    char field_dcfc[0xdd1c - 0xdcfc];
    tagSYMBOL *field_dd1c;          // 0xdd1c
};

class Tuple {
public:
    static int __fastcall QueryCallSsrSideEffect(tagSYMBOL *sym);
};

static __forceinline unsigned Bit(unsigned value, unsigned n)
{
    return value >> n & 1;
}

// @ 0x1010ad40 open 71% regalloc: the TLS state pointer is folded into the base instead of lea ecx,[eax+8], and the CanReadRealValue chain of the tail is laid out differently (profile-compiled)
int __fastcall Tuple::QueryCallSsrSideEffect(tagSYMBOL *sym)
{
    if (!CGnodes.value || ((tagTLS8 *)(tls_0 + 8))->field_dcf8)
        return 1;
    if (sym->storage != 4 || !Bit(sym->bits, 15))
        return 1;
    FunctionInfo *info = (FunctionInfo *)sym->info;
    tagTLS8 *state = (tagTLS8 *)(tls_0 + 8);
    if (state->field_dcf8)
        return 1;
    tagSYMBOL *fe = info->symbol;
    if (!state || !state->field_6e4 ||
        (g_MTDependencyGraph.value->field_8 && (state->field_dd1c->flags & 0x400000)))
        return 1;
    FESYMMAP::MapEntry *entry = state->symbols.buckets[fe->hash & 0x3ff];
    if (entry) {
        do {
            if (entry->sym == fe)
                break;
            entry = entry->next;
        } while (entry);
    }
    int safe = 0;
    if (entry)
        safe = entry->isBottomUpSafe;
    if (!safe)
        return 1;
    if (info->bottomUp.field_39 & 0x80) {
        if (!info->bottomUp.CanReadRealValue())
            return 1;
        if (info->bottomUp.ipKillDerefParamsBv->field_0)
            return 1;
        if ((sym->bits & 0x8000) && sym->info) {
            BottomUpInformation *bu = &((FunctionInfo *)sym->info)->bottomUp;
            if (!bu->CanReadRealValue())
                return 1;
            if (bu->hasInfiniteLoop)
                return 1;
            if (FPMOperationIsAllowed(FPM_OP_29) && !bu->get_hasNoIEEE())
                return 1;
        }
    }
    return (sym->field_5c >> 17) & 1;
}
