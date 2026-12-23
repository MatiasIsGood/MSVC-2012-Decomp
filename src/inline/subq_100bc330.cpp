// @ 0x100bc330 open 82% layout: whole body present; the original is a profiled build whose rare blocks sit in cold areas,
// and its call-graph/Pogo chain and FESYMMAP lookup are restructured against the 2005 source
// Whether one call tuple is a candidate for inlining: the per-call test of the inline pass.

struct tagSYMBOL;
struct tagFUNC;
struct tagCALLGRAPHNODE;

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                              // 0x4
    int field_8;
    tagSYM *base;                                   // 0xc
};

class Tuple {
public:
    void *vtable;                                   // 0
    Tuple *next;                                    // 4
    int opcode;                                     // 8
    unsigned char kind;                             // 0xc
    char pad_d[0x24 - 0xd];
    union { int field_24; tagSYMBOL *symbol; tagSYM *sym; }; // 0x24
    unsigned field_28;                              // 0x28
    char pad_2c[0x30 - 0x2c];
    Tuple *src;                                     // 0x30
    char pad_34[0x48 - 0x34];
    unsigned short field_48;                        // 0x48
};

struct tagCALLGRAPHNODE {
    char pad_0[0xfc];
    unsigned flags_fc;                              // 0xfc
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x28];
    unsigned field_28;                              // 0x28: the function's number
    char pad_2c[0x58 - 0x2c];
    tagCALLGRAPHNODE *cg;                           // 0x58
    unsigned field_5c;                              // 0x5c: flags
    unsigned short field_60;                        // 0x60: instruction size
    char pad_62[0xaa - 0x62];
    tagSYMBOL *field_aa;                            // 0xaa
    unsigned flags_ae;                              // 0xae
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *entry;                               // 0
};

struct tagMAPENTRY {
    tagMAPENTRY *next;                              // 0
    tagSYMBOL *symbol;                              // 4
    char pad_8[4];
    unsigned char field_c;                          // 0xc
};

struct ThreadState {
    char pad_0[0x858];
    tagMAPENTRY *symbols[0x400];                     // 0x858
    char pad_1858[0xdcf4 - 0x1858];
    int field_dcf4;
    char pad_dcf8[0xdd00 - 0xdcf8];
    int field_dd00;
    int field_dd04;
    int field_dd08;
    char pad_dd0c[0xdd24 - 0xdd0c];
    tagSYMBOL *field_dd24;
    char pad_dd28[0x1073c - 0xdd28];
    int field_1073c;
    char pad_10740[0x11598 - 0x10740];
    int field_11598;
    char pad_1159c[0x123f4 - 0x1159c];
    int field_123f4;
};

extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;

static __forceinline ThreadState *State()
{
    ThreadState *state = (ThreadState *)((void **)__readfsdword(0x2c))[tls_index];
    __assume(state != 0);
    return state;
}

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass, MaxInlineeSize, NoCodeGenPass, FWvmSafe;

int __fastcall is_entrypoint_helper(tagSYMBOL *sym, int flag);
int __fastcall InlCallTupleIsPtInlCandidate(Tuple *t, tagFUNC *f, tagSYMBOL *sym, int flag);
int __fastcall InlMightInlineEntry(tagSYMBOL *entry, tagSYMBOL *caller);
int __fastcall PogoIsNormalInlinee(Tuple *t);
void __fastcall PogoInlineWarn(tagFUNC *f, Tuple *t, char *msg);
int __fastcall SSGetIsExpanding(tagSYMBOL *sym);
int __fastcall IsReadDeterministic(tagSYMBOL *sym);
unsigned short *__fastcall und_namew(tagSYMBOL *sym, int flags);
unsigned short *__fastcall GetDPCallSiteInfoStr();
void __cdecl error(int number, ...);

extern char g_10028148[];

int __fastcall InlCallTupleIsCandidate(Tuple *call, tagFUNC *f, int a3, int a4, int a5)
{
    ThreadState *tls = State();
    Tuple *callee = call->src;
    tagSYMBOL *e;
    tagCALLGRAPHNODE *cg;
    unsigned fl;

    if (callee->kind == 4)
        e = callee->symbol;
    else
        e = callee->sym->base->symbol;
    if (tls->field_123f4 != 0) {
        if (is_entrypoint_helper(e, 0) != 0)
            return 0;
        if (FWvmSafe.value != 0) {
            for (Tuple *t = call->src; t != 0; t = t->next) {
                unsigned m = (1u << t->kind) & 6;
                if (m == 0)
                    continue;
                Tuple *x = (Tuple *)t->field_24;
                if (!*(void **)((char *)x + 0x18))
                    continue;
                Tuple *inner = *(Tuple **)((char *)x + 0x18);
                if (inner->opcode != 0x50d && inner->opcode != 0x524)
                    continue;
                Tuple *a = inner->src;
                unsigned m2 = (1u << a->kind) & 6;
                if (m2 == 0)
                    continue;
                Tuple *y = (Tuple *)a->field_24;
                if (!*(void **)((char *)y + 0x18))
                    continue;
                Tuple *c = *(Tuple **)((char *)y + 0x18);
                if (c->kind != 0x12)
                    continue;
                unsigned short op = *(unsigned short *)((char *)c + 0x48);
                if (op == 0x21e || op == 0x608)
                    return 0;
            }
        }
    }
    if (call->field_48 & 1)
        return 0;
    cg = e->cg;
    if (!CGnodes.value || tls->field_dd00 != 0 || cg == 0 || ((cg->flags_fc >> 8) & 1) == 0 ||
        WpaBUPass.value != 0) {
        if (InlCallTupleIsPtInlCandidate(call, f, e, a5) == 0)
            return 0;
    }
    if (tls->field_1073c == 1 && (e->flags_ae & 0x400) != 0)
        e = e->field_aa;
    if (tls->field_dd24 != 0) {
        if ((tls->field_dd24->field_5c & 0x8000000) != 0)
            return 0;
        tagMAPENTRY *entry = tls->symbols[e->field_28 & 0x3ff];
        if (entry != 0) {
            if (entry->symbol != e)
                return 0;
            if (entry->field_c & 1)
                return 0;
        }
    }
    fl = e->field_5c;
    if ((fl & 0x10) == 0 || (a4 & 0xf00) != 0) {
        if (InlMightInlineEntry(e, f->entry) == 0)
            return 0;
        if (a3 != 0 && (e->field_5c & 0x100) != 0)
            return 0;
    }
    if ((fl & 0x2000) == 0 && (fl & 0x200) != 0) {
        if (tls->field_dcf4 != 0 && FWvmSafe.value == 0) {
            if (tls->field_1073c == 2)
                PogoInlineWarn(f, call, g_10028148);
            return 0;
        }
    } else {
        if (tls->field_1073c == 2 && PogoIsNormalInlinee(call))
            return 1;
        if (tls->field_dd08 != 0 && tls->field_dcf4 == 0)
            return 1;
    }
    if (e->field_60 < MaxInlineeSize.value || (fl & 0x2000) != 0) {
        // small enough, or forced
    } else if (tls->field_dcf4 == 0 || e->cg == 0) {
        return 0;
    } else if (IsReadDeterministic(e)) {
        if (SSGetIsExpanding(e)) {
            error(0x617, und_namew(e, 1), GetDPCallSiteInfoStr());
            tls->field_11598 = 1;
            return 0;
        }
    } else if (NoCodeGenPass.value == 0 || SSGetIsExpanding(e)) {
        return 0;
    }
    if ((fl & 0x2080) != 0 || tls->field_dcf4 != 0)
        return 1;
    return 0;
}
