// Add the read and write effects of restricted pointers at a call.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(call)

struct tagSSRTREE;
class BottomUpInformation {
public:
    bool get_ipNoUnknownRefs();
    tagSSRTREE *get_ipRefdGlobs();
    bool get_ipNoGlobalStateMods();
    bool get_ipNoGlobalStateRefs();
};

struct CallInfo {
    char field_0[0x50];
    BottomUpInformation info;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;
    char field_35[6];
    unsigned flags;
    char field_3f[0x19];
    CallInfo *call;
};
#pragma pack(pop)

struct tagSYM {
    int field_0;
    tagSYMBOL *fe;
    unsigned char kind;
    char field_9[0xf];
    Tuple *owner;
};

struct RestrictEntry {
    RestrictEntry *next;
    tagSYM *item;
};

struct CallState {
    char field_0[0xdd00];
    int field_dd00;
    char field_dd04[0x20];
    tagSYMBOL *current;
    char field_dd28[0xec0];
    RestrictEntry *restricted;
};

extern __declspec(thread) CallState tls_0;
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
int WpaTupIsNoAliasCall(Tuple *);
int SsrTreeFindSymInTree(tagSSRTREE *, tagSYMBOL *);
unsigned IndirPasAux(tagSYM *, tagBV *, unsigned, tagBLOCK *, int *);

// @ 0x100cf330 open 87% regalloc: the two read/write decisions and the PAS index share different registers
void ItfAddRestrictUserVarDerefSideEffect(Tuple *call, tagBV *bv, unsigned arg, tagBLOCK *block)
{
    int writes = 1, reads = 1;
    tagSSRTREE *globals = 0;
    if (!tls_0.restricted)
        return;
    tagSYMBOL *callee;
    if (call->kind != 0x12)
        callee = Tuple::GetCallFeSym(call);
    else
        callee = (tagSYMBOL *)call->src->next->next->sym->owner->src->field_24;

    if (CGnodes.value && !tls_0.field_dd00 && callee && callee != tls_0.current &&
        callee->kind == 4 && (callee->flags & 0x8000)) {
        if (Read_call(callee)->info.get_ipNoUnknownRefs())
            globals = Read_call(callee)->info.get_ipRefdGlobs();
        if (Read_call(callee)->info.get_ipNoGlobalStateMods())
            writes = 0;
        if (Read_call(callee)->info.get_ipNoGlobalStateRefs())
            reads = 0;
    } else if (WpaTupIsNoAliasCall(call)) {
        return;
    }

    RestrictEntry *entry = tls_0.restricted;
    for (RestrictEntry *e = entry; e; e = e->next) {
        tagSYM *sym = e->item;
        if (sym->kind == 4 || (!writes && !reads))
            continue;
        if (sym->kind != 5 && PogoMasterFlag.value != 1 && sym->kind != 6 &&
            globals && !SsrTreeFindSymInTree(globals, sym->fe))
            continue;
        int out;
        unsigned pas = IndirPasAux(sym, bv, arg, block, &out);
        if (reads)
            Tuple::AppendSrcSymSet(call, pas);
        if (writes)
            Tuple::AppendDstSymSet(call, pas);
    }
}
