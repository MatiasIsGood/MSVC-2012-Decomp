// build: /Zc:wchar_t-
// PrepareInlinee from inline.obj: decide whether, and how, one candidate call is inlined.

struct tagSYMBOL;
struct tagFUNC;
struct tagCANDIDATES;

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;   // 0x4
    int field_8;
    tagSYM *base;        // 0xc
};

class Tuple {
public:
    void *vtable;                                  // 0x00
    Tuple *next;                                   // 0x04
    int opcode;                                    // 0x08
    unsigned char kind;                            // 0x0c
    char pad_d[0x10 - 0xd];
    unsigned type;                                 // 0x10
    int field_14;                                  // 0x14
    Tuple *prev;                                   // 0x18
    union { void *block; int field_1c; };           // 0x1c
    unsigned short line;                           // 0x20
    unsigned short field_22;                       // 0x22
    union { int field_24; tagSYM *sym; };           // 0x24
    unsigned field_28;                             // 0x28
    char pad_2c[0x30 - 0x2c];
    Tuple *dst;                                   // 0x30
    static Tuple *__fastcall MakeBlock();
    static void __fastcall Free(Tuple *t);
};

struct tagCANDIDATES {
    char pad_0[4];
    Tuple *call;                                   // 0x04
    char pad_8[0x10 - 8];
    unsigned wlo;                                  // 0x10
    unsigned whi;                                  // 0x14
    int field_18;                                  // 0x18
    unsigned flags;                                // 0x1c
};

struct tagCALLGRAPHNODE {
    char pad_0[0xfc];
    unsigned flags_fc;                             // 0xfc
};

struct tagSYMBOL {
    char pad_0[0x28];                               // 0x00
    unsigned field_28;                             // 0x28
    char pad_2c[0x58 - 0x2c];
    tagCALLGRAPHNODE *cg;                          // 0x58
    unsigned field_5c;                             // 0x5c: flags
};

#define OPBLOCK 0x15

struct tagFUNC {
    tagSYMBOL *entry;                              // 0x00
    tagSYMBOL *retSym;                             // 0x04
    void *graph;                                   // 0x08
    char pad_c[0x20 - 0xc];
    unsigned pragstat;                             // 0x20
    char pad_24[0xe4 - 0x24];
    unsigned flags;                                // 0xe4
    unsigned field_e8;                             // 0xe8
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                                  // 0x1c
};

struct tagGRAPH {
    tagBLOCK *first;                               // 0x00
    tagBLOCK *last;                                // 0x04
};

struct TlsInline {
    char pad_0[0x850];
    void *field_850;                               // 0x850
    char pad_854[0xdb14 - 0x854];
    void *field_db14;                              // 0xdb14
    void *field_db18;                              // 0xdb18
    char pad_db1c[0xdb28 - 0xdb1c];
    void *field_db28;                              // 0xdb28
    char pad_db2c[0xdb4c - 0xdb2c];
    void *field_db4c;                              // 0xdb4c
    char pad_db50[0xdcf4 - 0xdb50];
    int field_dcf4;                                // 0xdcf4
    char pad_dcf8[0xead8 - 0xdcf8];
    int nodesFromInlining;                         // 0xead8
    int funcSize;                                  // 0xeadc
    char pad_eae0[0xebb4 - 0xeae0];
    int field_ebb4;                                // 0xebb4
    char pad_ebb8[0x1073c - 0xebb8];
    int state;                                     // 0x1073c
    char pad_10740[0x123f4 - 0x10740];
    int field_123f4;                               // 0x123f4
    char pad_123f8[0x12418 - 0x123f8];
    int field_12418;                               // 0x12418
};

extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;
extern int NoCodeGenPass;
extern int PogoFlag;
extern int Globopt_flag;
extern int Wvm_flag;
extern int WvmUnsupportedCode;
extern int BottomOpt;

static __forceinline TlsInline *Tls()
{
    TlsInline *tls = (TlsInline *)((void **)__readfsdword(0x2c))[tls_index];
    __assume(tls != 0);
    return tls;
}

int __fastcall InlAllocaRelatedChecks(tagFUNC *, tagSYMBOL *, int, int, int);
void __fastcall MscRVOProcessFunc(tagFUNC *);
void __fastcall MscRVOCleanup(tagFUNC *);
tagSYM *__fastcall EntryHasReturnUDT(Tuple *entry);
int __fastcall NumActualAddresses(tagFUNC *f, Tuple *t, Tuple *end);
int __fastcall NumCanSubstituteActualAddresses(Tuple *t, int n);
void __fastcall SubstituteActualAddresses(Tuple *t, int flag);
long __fastcall DoInline(tagFUNC *, int, long, int, unsigned __int64);
void __fastcall precanon_CxxEH(tagFUNC *func, int isFunclet, int reuse);
void __fastcall CxxEH_canons(tagFUNC *func, int flag);
void __fastcall postprocess_CxxEH(tagFUNC *func, int phase);
int __fastcall PogoCreateCallSite(tagFUNC *f, Tuple *call, tagFUNC *inlinee);
void __fastcall PogoInlineWarn(tagFUNC *f, Tuple *t, char *msg);
int __cdecl PogoPrint(int level, const char *fmt, ...);
char *__fastcall und_name_aux(tagSYMBOL *sym, int flags, int wide);
bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *sym);
int __fastcall WvmCanInlineFunc(tagFUNC *f);
int __fastcall WvmContainsSecurityCheckedCall(tagFUNC *f);
int __fastcall MscCheckAsm(tagFUNC *f);
int __fastcall OmpTransform(tagFUNC *f);
Tuple *__fastcall PtInlGetInlinee(tagFUNC *f, Tuple *call);
extern Tuple *EH_FlagInits;
extern Tuple *EH_FlagsRoot;
extern Tuple *EH_CondVar;
extern Tuple *EH_SaveFlagInits;
extern char g_1001695c[];
extern char g_10028198[];
extern char g_100281ac[];
extern char g_100281bc[];
extern char g_100281e0[];

// @ 0x100951f0 open 75% regalloc: TLS base cached instead of reloaded per use, EH state through globals instead of TLS fields, frame 4 bytes short (0x18 vs 0x1c), profile-driven block order
int __fastcall PrepareInlinee(tagFUNC *inlinee, tagFUNC *f, tagCANDIDATES *cand, long *budget, int depth,
                              int p8, int pflags, int placeFlag)
{

    Tuple *entryTup;
    tagSYMBOL *e;
    unsigned fl;
    int flags;
    Tuple *savedInits;
    int nodes;
    int nAddr;

    entryTup = ((tagBLOCK *)((tagGRAPH *)inlinee->graph)->first)->first->next;
    while (entryTup && entryTup->kind != 0x17)
        entryTup = entryTup->next;
    {
        Tuple *callee = cand->call->dst;
        if (callee->kind == 4)
            e = (tagSYMBOL *)callee->sym;
        else
            e = callee->sym->base->symbol;
    }
    flags = pflags;
    if (f->flags & 0x4000000)
        flags |= 1;
    if (f->flags & 4)
        flags |= 0x10;
    fl = cand->flags;
    if (fl & 4)
        flags |= 2;
    if (fl & 1)
        flags |= 4;
    if (fl & 8)
        flags |= 8;
    if ((inlinee->flags & 0x40) != 0) {
        if ((fl & 2) != 0)
            return 0;
    }
    if ((fl & 0x10) == 0 && InlAllocaRelatedChecks(inlinee, e, (inlinee->flags >> 12) & 1, placeFlag, flags) == 0)
        return 0;
    if (Tls()->field_123f4 != 0 &&
        (WvmCanInlineFunc(inlinee) == 0 ||
         (Wvm_flag != 0 && (fl & 2) != 0 &&
          (WvmContainsSecurityCheckedCall(inlinee) != 0 || (WvmUnsupportedCode & 0x3000) != 0))))
        return 0;
    if ((e->field_5c & 0x2000) == 0 && (fl & 0x10) == 0) {
        if (((inlinee->flags & 0x80000000u) != 0 && (f->flags & 0x80000000u) == 0) ||
            ((f->flags & 0x80000000u) != 0)) {
            if (Tls()->state == 2)
                PogoInlineWarn(f, cand->call, (char *)g_10028198);
            return 0;
        }
    }
    if ((inlinee->flags & 0x400000) != 0) {
        if ((inlinee->flags & 0x800000) != 0)
            return 0;
        OmpTransform(inlinee);
    }
    MscRVOProcessFunc(inlinee);
    MscRVOCleanup(inlinee);
    savedInits = EH_FlagInits;
    if ((inlinee->flags & 0x1800000) != 0) {
        Tuple *tmp = 0, *tmp2;
        Tuple *savedRoot;
        int savedCond = 0;
        if ((f->entry->field_5c & 0x1000) != 0 && (fl & 0x10) == 0) {
            if (BottomOpt != 0 && inlinee->entry->cg != 0 && (inlinee->entry->cg->flags_fc & 0x400) != 0) {
                cand->flags |= 0x10;
            } else {
                if (Tls()->state == 2)
                    PogoInlineWarn(f, cand->call, (char *)g_100281ac);
                return 0;
            }
        }
        precanon_CxxEH(inlinee, (cand->flags >> 4) & 1, 1);
        savedRoot = EH_FlagsRoot;
        if (cand->flags & 0x10) {
            savedCond = (int)EH_CondVar;
            EH_FlagsRoot = 0;
            tmp = Tuple::MakeBlock();
            tmp->opcode = OPBLOCK;
            tmp->line = 0;
            EH_FlagInits = tmp;
            tmp2 = Tuple::MakeBlock();
            tmp2->opcode = OPBLOCK;
            tmp2->line = 0;
            tmp->next = tmp2;
            tmp2->prev = tmp;
        }
        CxxEH_canons(inlinee, 1);
        postprocess_CxxEH(inlinee, 1);
        savedInits = EH_FlagInits;
        if (cand->flags & 0x10) {
            while (tmp) {
                Tuple *n = tmp->next;
                Tuple::Free(tmp);
                tmp = n;
            }
            EH_FlagsRoot = savedRoot;
            EH_CondVar = (Tuple *)savedCond;
            savedInits = EH_SaveFlagInits;
        }
    }
    EH_FlagInits = savedInits;
    if (Tls()->state == 2) {
        if (PogoCreateCallSite(f, cand->call, inlinee) == 0)
            return 0;
    } else if (Tls()->state == 1) {
        PogoPrint(0x7f, "INL:\tInlining %s (%d instrs) into ", und_name_aux(inlinee->entry, 1, 1),
                  *((int *)inlinee->entry + 0x8e / 4));
        PogoPrint(0x7f, "%s (linear flow)\n", und_name_aux(f->entry, 1, 1));
    }
    if ((cand->flags & 0x10) == 0 || (PtInlGetInlinee(inlinee, cand->call), (cand->flags & 0x10) == 0)) {
        unsigned ifl = inlinee->flags;
        tagSYM *udt = EntryHasReturnUDT(entryTup);
        if ((ifl & 0x140000) != 0 && udt != 0) {
            if (NoCodeGenPass == 0 && Tls()->state == 2)
                PogoInlineWarn(f, cand->call, (char *)g_100281bc);
            return 0;
        }
    }
    nAddr = NumActualAddresses(f, cand->call, entryTup);
    if (nAddr > 0 && NumCanSubstituteActualAddresses(entryTup, nAddr) > 0)
        SubstituteActualAddresses(entryTup, placeFlag);
    nodes = DoInline(inlinee, depth + cand->field_18, *budget / p8, flags,
                     ((unsigned __int64)cand->whi << 32) | cand->wlo);
    Tls()->nodesFromInlining = nodes;
    if ((e->field_5c & 0x2000) == 0) {
        *budget -= nodes;
        Tls()->funcSize += nodes;
    }
    return 1;
}


