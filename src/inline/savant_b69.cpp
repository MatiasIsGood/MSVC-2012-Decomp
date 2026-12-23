// inline.obj: the per-candidate checks and bookkeeping done before a callee is inlined, the walk over an inlinee's
// tuples, and the driver that copies one in.
// Offsets are read off 17.00.61030.

#include <intrin.h>
#include "accessors.h"

// One member of Tuple that tuple.h does not declare yet, added by its own declaration line (as invariantargs.cpp does).
#define QuerySideEffect(arg) QuerySideEffect(arg); static int QueryCallSsrSideEffect(tagSYMBOL *)
#include "tuple.h"
#undef QuerySideEffect

CHECKED_READ(field_1c)

struct tagSYMBOL;
struct tagSYM;
struct tagFUNC;
struct tagCANDIDATES;
struct tagINL_WARNING;

// ---- layouts ----
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *firstTuple;                              // 0x1c
    Tuple *lastTuple;                               // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *firstBlock;                          // 0x0
    tagBLOCK *lastBlock;                           // 0x4
};
struct CallGraphNode {
    char pad_0[0xcf];
    unsigned instrCount;                            // 0xcf
};
struct tagSYMBOL {
    int field_0;
    const char *name;                               // 0x4
    char pad_8[0x20];
    int field_28;                                   // 0x28
    char pad_2c[0x2c];
    CallGraphNode *node;                            // 0x58
    unsigned field_5c;                              // 0x5c
};
struct tagSYM {
    char pad_0[0xc];
    tagSYM *field_c;                                // 0xc
    char pad_10[0x5c - 0x10];
    unsigned field_5c;                              // 0x5c
};
struct tagFUNC {
    tagSYMBOL *sym;                                 // 0x0
    int field_4;
    tagFLOWGRAPH *flowGraph;                        // 0x8
    char pad_c[0x48 - 0xc];
    int field_48;                                   // 0x48
    char pad_4c[0xdc - 0x4c];
    unsigned char field_dc;                         // 0xdc
    char pad_dd[0xe4 - 0xdd];
    unsigned field_e4;                              // 0xe4
    unsigned field_e8;                              // 0xe8
};
struct tagCANDIDATES {
    tagCANDIDATES *next;                            // 0x0
    Tuple *field_4;                                 // 0x4
    unsigned char field_8;                          // 0x8
    char pad_9[7];
    unsigned __int64 field_10;                       // 0x10
    unsigned char field_18;                         // 0x18
    char pad_19[3];
    unsigned char field_1c;                         // 0x1c
};
struct InlTlsSub {
    char pad_0[0x398];
    unsigned char field_398;                        // 0x398
};
struct ThreadState {
    char pad_0[0x850];
    InlTlsSub *field_850;                           // 0x850
    char pad_854[0x858 - 0x854];
    void *field_858;                                // 0x858  hash buckets
    char pad_85c[0xdb14 - 0x85c];
    Tuple *field_db14;                              // 0xdb14
    Tuple *field_db18;                              // 0xdb18
    char pad_db1c[0xdb28 - 0xdb1c];
    Tuple *field_db28;                              // 0xdb28
    char pad_db2c[0xdb4c - 0xdb2c];
    Tuple *field_db4c;                              // 0xdb4c
    char pad_db50[0xdc4c - 0xdb50];
    int field_dc4c;                                 // 0xdc4c
    char pad_dc50[0xdcb0 - 0xdc50];
    int field_dcb0;                                 // 0xdcb0
    char pad_dcb4[0xdcbc - 0xdcb4];
    int field_dcbc;                                 // 0xdcbc
    char pad_dcc0[0xdcf4 - 0xdcc0];
    int optimizing;                                 // 0xdcf4
    char pad_dcf8[0xead8 - 0xdcf8];
    int field_ead8;                                 // 0xead8
    int field_eadc;                                 // 0xeadc
    char pad_eae0[0xeba0 - 0xeae0];
    int field_eba0;                                 // 0xeba0
    int field_eba4;                                 // 0xeba4
    tagINL_WARNING *warningHead;                    // 0xeba8
    tagINL_WARNING **warningTail;                   // 0xebac
    int pogoEdited;                                 // 0xebb4
    char pad_ebb8[0x1073c - 0xebb8];
    int pogoPhase;                                  // 0x1073c
    char pad_10740[0x123f4 - 0x10740];
    int inlining;                                   // 0x123f4
    char pad_123f8[0x12418 - 0x123f8];
    unsigned field_12418;                           // 0x12418
};
extern __declspec(thread) ThreadState tls_0;

extern char g_1001695c[];
extern char g_10028198[];
extern char g_100281ac[];
extern char g_100281bc[];
extern char g_100281e0[];

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value_;
public:
    operator T() const { return value_; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

void __fastcall MscRVOProcessFunc(tagFUNC *);
void __fastcall MscRVOCleanup(tagFUNC *);
tagSYM *__fastcall EntryHasReturnUDT(Tuple *);
int __fastcall NumActualAddresses(tagFUNC *, Tuple *, Tuple *);
long __fastcall DoInline(tagFUNC *, int, long, int, unsigned __int64);
int __fastcall NumCanSubstituteActualAddresses(Tuple *, int);
void __fastcall SubstituteActualAddresses(Tuple *, int);
void __fastcall precanon_CxxEH(tagFUNC *, int, int);
void __fastcall CxxEH_canons(tagFUNC *, int);
void __fastcall postprocess_CxxEH(tagFUNC *);
tagFUNC *__fastcall PtInlGetInlinee(tagFUNC *, Tuple *);
int __fastcall MscCheckAsm(tagFUNC *);
void __fastcall PogoInlineWarn(tagFUNC *, Tuple *, char *);
int __fastcall WvmCanInlineFunc(tagFUNC *);
int __fastcall WvmContainsSecurityCheckedCall(tagFUNC *);
int __fastcall OmpTransform(tagFUNC *);
bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *);
int __fastcall PogoCreateCallSite(tagFUNC *, Tuple *, tagFUNC *);
char *__fastcall und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoPrint(int, const char *, ...);
int __fastcall InlAllocaRelatedChecks(tagFUNC *, tagSYMBOL *, int, int, int);

// @ 0x100951f0 open 86% layout: whole body; the profiled cold blocks (16 jmps back to the hot path) are not reproduced and the registers follow them: func's flags stay in ecx while cand's are tested from memory; the frame is 4 bytes short (forceable pad) and the TLS base loads differ
int __fastcall PrepareInlinee(tagFUNC *func, tagFUNC *inlinee, tagCANDIDATES *cand, long *budget,
                              int a, int divisor, int flags, int d)
{
    Tuple *firstTuple = func->flowGraph->firstBlock->firstTuple;
    Tuple *entry = firstTuple->next;
    while (entry && entry->kind != 0x17)
        entry = entry->next;

    Tuple *call = cand->field_4;
    tagSYMBOL *entrySym;
    {
        Tuple *s = call->src;
        if (s->kind == 4) {
            entrySym = (tagSYMBOL *)s->field_24;
        } else {
            void *p = *(void **)((char *)s->field_24 + 0xc);
            entrySym = (tagSYMBOL *)*(void **)((char *)p + 4);
        }
    }

    if (inlinee->field_e4 & 0x4000000)
        flags |= 1;
    if (inlinee->field_e4 & 4)
        flags |= 0x10;
    if (Read_field_1c(cand) & 4)
        flags |= 2;
    if (Read_field_1c(cand) & 1)
        flags |= 4;
    if (Read_field_1c(cand) & 8)
        flags |= 8;

    if (func->field_e4 & 0x40) {
        if (tls_0.optimizing) {
            if (MscCheckAsm(func)) {
                if (!(Read_field_1c(cand) & 0x10)) {
                    if (tls_0.pogoPhase == 2)
                        PogoInlineWarn(inlinee, (Tuple *)&tls_0, g_10028198);
                    return 0;
                }
            }
        }
    }

    if (!(Read_field_1c(cand) & 0x10)) {
        if ((flags & 0x10) && (func->field_e4 & 2))
            return 0;
        int bit = (func->field_e4 >> 12) & 1;
        if (InlAllocaRelatedChecks((tagFUNC *)bit, (tagSYMBOL *)entrySym, bit, d, flags) == 0)
            return 0;
    }

    if (tls_0.field_850->field_398 & 2) {
        if (WvmCanInlineFunc(func) == 0)
            return 0;
        if (tls_0.inlining && (cand->field_1c & 2)) {
            if (WvmContainsSecurityCheckedCall(func))
                return 0;
            if (tls_0.field_12418 & 0x3000)
                return 0;
        }
    }

    if (func->field_e8 & 0x800000) {
        if (func->field_e8 & 0x1000000)
            return 0;
        OmpTransform(func);
    }

    MscRVOProcessFunc(func);
    MscRVOCleanup(func);

    if (func->field_e4 & 0x1800000) {
        if (inlinee->field_e4 & 0x4000000) {
            d = cand->field_1c;
            if (!(d & 0x10)) {
                if (!SSGetEEAlwaysPartialInline(func->sym)) {
                    if (tls_0.pogoPhase == 2)
                        PogoInlineWarn(inlinee, call, g_100281ac);
                    return 0;
                }
                cand->field_1c = (unsigned char)(d | 0x10);
            }
        }
        int reuse = (cand->field_1c >> 4) & 1;
        precanon_CxxEH(func, 1, reuse);
        Tuple *saved14;
        Tuple *saved18;
        Tuple *list;
        if (cand->field_1c & 0x10) {
            saved14 = tls_0.field_db4c;
            saved18 = tls_0.field_db28;
            tls_0.field_db4c = 0;
            Tuple *b1 = Tuple::MakeBlock();
            tls_0.field_db14 = b1;
            Tuple *b2 = Tuple::MakeBlock();
            b1->next = b2;
            b2->prev = b1;
        } else {
            saved14 = (Tuple *)flags;
            saved18 = (Tuple *)flags;
            list = (Tuple *)flags;
        }
        CxxEH_canons(func, 1);
        postprocess_CxxEH(func);
        if (cand->field_1c & 0x10) {
            tls_0.field_db4c = saved14;
            tls_0.field_db28 = saved18;
            for (Tuple *p = list; p; ) {
                Tuple *n = p->next;
                Tuple::Free(p);
                p = n;
            }
            tls_0.field_db14 = tls_0.field_db18;
        }
    }

    if (tls_0.pogoPhase == 2) {
        if (PogoCreateCallSite(inlinee, call, func) == 0)
            return 0;
        if (tls_0.pogoPhase == 0)
            tls_0.pogoEdited = 1;
    } else if (tls_0.pogoPhase == 1) {
        tagSYMBOL *sym = func->sym;
        CallGraphNode *node = sym->node;
        PogoPrint(0x7f, g_100281bc, und_name_aux(sym, 0, 1), node->instrCount);
        PogoPrint(0x7f, g_100281e0, und_name_aux(inlinee->sym, 0, 1));
    }

    int hasUDT;
    if (cand->field_1c & 0x10) {
        hasUDT = (int)PtInlGetInlinee(func, call);
        if (!(cand->field_1c & 0x10))
            hasUDT = EntryHasReturnUDT(entry) != 0;
    } else {
        hasUDT = EntryHasReturnUDT(entry) != 0;
    }

    if ((func->field_e4 & 0xa00000) && hasUDT) {
        if (NoCodeGenPass)
            return 0;
        if (tls_0.pogoPhase == 2)
            PogoInlineWarn(inlinee, call, g_1001695c);
        return 0;
    }

    int n = NumActualAddresses(func, entry, call);
    if (n > 0 && NumCanSubstituteActualAddresses(entry, n) > 0)
        SubstituteActualAddresses(entry, a);

    long r = DoInline(func, cand->field_18 + a, *budget / divisor, flags, cand->field_10);
    tls_0.field_ead8 = r;
    if (!(entrySym->field_5c & 0x2000)) {
        *budget -= r;
        tls_0.field_eadc += r;
    }
    return 1;
}

// ---- ExamineInlinee: walk an inlinee's tuples and the argument map they define ----
struct tagARGMAP {
    tagARGMAP *next;                                // 0x0
    char pad_4[8];
    Tuple *tuple;                                   // 0xc
    int field_10;                                   // 0x10
    char pad_14[0x14];
    int field_28;                                   // 0x28
};
struct InlSym {
    char pad_0[8];
    unsigned char kind;                             // 0x8
    char pad_9[3];
    InlSym *base;                                   // 0xc
    char pad_10[8];
    Tuple *definition;                              // 0x18
    char pad_1c[0x18];
    tagARGMAP *field_34;                            // 0x34
};

int __fastcall InstrKills(Tuple *, Tuple *);
int __fastcall RecursiveInstrKills(Tuple *, Tuple *);
int __fastcall SduTreeQuerySideEffect(Tuple *);
int __fastcall SduTreeQuerySideEffect2(Tuple *);
int __fastcall ExpressionIsTooExpensive(Tuple *);
int __fastcall ExamineInlinee(Tuple *, tagARGMAP *, Tuple **);

// @ 0x100bb180 open 71% other: whole body; the original recomputes 1 << kind at each test and keeps more values in memory where this build reuses a register; block order comes from the profile
int __fastcall ExamineInlinee(Tuple *t, tagARGMAP *map, Tuple **out)
{
    int count = 0;
    int flag = 0;
    int labels = 0;
    Tuple *cur = t;
    int n528 = 0;
    Tuple *saved = 0;
    Tuple *outer = 0;
    int n24 = 0;

    if (map) {
        for (tagARGMAP *p = map; p; p = p->next)
            if (p->tuple)
                count++;
    }

    for (;;) {
        while (cur) {
            if (cur->flags & 1) {
                unsigned op = cur->opcode;
                if (op == 0x528) {
                    n528++;
                    if (!saved)
                        saved = cur;
                } else if (op == 0x555) {
                    flag = 1;
                } else if (op == 0x579) {
                    Tuple *local;
                    void *a1 = *(void **)((char *)cur + 0x3c);
                    void *a2 = *(void **)((char *)a1 + 4);
                    void *a3 = *(void **)((char *)a2 + 0x34);
                    void *a4 = *(void **)((char *)a3 + 8);
                    void *a5 = *(void **)a4;
                    ExamineInlinee(*(Tuple **)((char *)a5 + 0x1c), map, &local);
                    count = 0;
                    for (tagARGMAP *p = map; p; p = p->next)
                        if (p->tuple)
                            count++;
                } else if (op == 0x58d) {
                    Tuple *local;
                    ExamineInlinee(*(Tuple **)((char *)cur + 0x3c), map, &local);
                    count = 0;
                    for (tagARGMAP *p = map; p; p = p->next)
                        if (p->tuple)
                            count++;
                }

                if (count > 0) {
                    for (tagARGMAP *p = map; p; p = p->next) {
                        Tuple *u = p->tuple;
                        if (!u)
                            continue;
                        if (u->kind == 2) {
                            if (InstrKills(cur, u)) {
                                Tuple::Free(u);
                                count--;
                                p->tuple = 0;
                            }
                        } else if (u->kind == 3) {
                            if (RecursiveInstrKills(cur, u)) {
                                Tuple::Free(u);
                                count--;
                                p->tuple = 0;
                            }
                        } else if (u->kind == 6) {
                            if (InstrKills(cur, u)) {
                                Tuple::Free(u);
                                count--;
                                p->tuple = 0;
                            } else {
                                Tuple *s = u->src;
                                if (s && ((1 << s->kind) & 6) && ((InlSym *)s->sym)->definition &&
                                    RecursiveInstrKills(cur, u)) {
                                    Tuple::Free(u);
                                    count--;
                                    p->tuple = 0;
                                }
                            }
                        }

                        u = p->tuple;
                        if (!u)
                            continue;
                        if (labels <= 0 && !u->ud_link)
                            continue;
                        if (Tuple::QuerySideEffectHelper(u, 1)) {
                            Tuple::Free(p->tuple);
                            count--;
                            p->tuple = 0;
                            continue;
                        }
                        unsigned char k = u->kind;
                        if (((1 << k) & 0xffe) == 0) {
                            Tuple *s = u->src;
                            for (; s; s = s->next) {
                                if (SduTreeQuerySideEffect2(s)) {
                                    Tuple::Free(p->tuple);
                                    count--;
                                    p->tuple = 0;
                                    break;
                                }
                            }
                            if (s)
                                continue;
                        } else {
                            if (((1 << k) & 6) && ((InlSym *)u->sym)->definition) {
                                if (SduTreeQuerySideEffect(((InlSym *)u->sym)->definition)) {
                                    Tuple::Free(p->tuple);
                                    count--;
                                    p->tuple = 0;
                                    continue;
                                }
                            }
                            if (k == 6) {
                                Tuple *s = u->src;
                                if (s && ((1 << s->kind) & 6) && ((InlSym *)s->sym)->definition) {
                                    if (SduTreeQuerySideEffect(((InlSym *)s->sym)->definition)) {
                                        Tuple::Free(p->tuple);
                                        count--;
                                        p->tuple = 0;
                                        continue;
                                    }
                                }
                            }
                        }
                        u = p->tuple;
                        if (((1 << u->kind) & 6) && ((InlSym *)u->sym)->definition) {
                            if (ExpressionIsTooExpensive(u)) {
                                Tuple::Free(p->tuple);
                                count--;
                                p->tuple = 0;
                            }
                        }
                    }
                }

                for (Tuple *e = cur->dst; e; e = e->next) {
                    if (e->kind == 2) {
                        InlSym *sym = (InlSym *)e->sym;
                        if (sym->kind != 5)
                            continue;
                        tagARGMAP *def = sym->base->field_34;
                        if (!def->tuple)
                            continue;
                        Tuple::Free(def->tuple);
                        count--;
                        def->tuple = 0;
                    } else if (e->kind == 6) {
                        if (!(e->operandFlags & 0x100))
                            continue;
                        Tuple *s = e->src;
                        if (s->kind != 2)
                            continue;
                        InlSym *sym = (InlSym *)s->sym;
                        if (sym->kind != 5)
                            continue;
                        tagARGMAP *def = sym->base->field_34;
                        if (!def->tuple)
                            continue;
                        Tuple::Free(def->tuple);
                        count--;
                        def->tuple = 0;
                    }
                }

                for (Tuple *e = cur->src; e; e = e->next) {
                    unsigned char k = e->kind;
                    if (k == 2) {
                        InlSym *sym = (InlSym *)e->sym;
                        if (sym->kind != 5)
                            continue;
                        tagARGMAP *def = sym->base->field_34;
                        Tuple *dc = def->tuple;
                        if (!dc)
                            continue;
                        int bit = (e->operandFlags >> 7) & 1;
                        if (bit && dc->kind == 4) {
                            Tuple::Free(dc);
                            def->tuple = 0;
                            count--;
                            continue;
                        }
                        if (e->operandFlags & 0x100) {
                            def->tuple = 0;
                            continue;
                        }
                        unsigned char dk = def->tuple->kind;
                        bool freeIt = false;
                        if ((1 << dk) & 0x180) {
                            bool x = ((1 << ((e->type.bits >> 12) & 0x1f)) & 0x1e) != 0;
                            bool y = ((1 << ((def->tuple->type.bits >> 12) & 0x1f)) & 0x1e) != 0;
                            if (x != y || def->field_28)
                                freeIt = true;
                        } else if ((1 << dk) & 0x18) {
                            if (!((((1 << ((e->type.bits >> 12) & 0x1f)) & 0x1e) != 0) &&
                                  (e->type.bits & 0xfff) == 4))
                                freeIt = true;
                        } else if (dk != 2) {
                            if (def->tuple->ud_link || def->field_28 || (bit && dk == 6))
                                freeIt = true;
                        }
                        if (freeIt) {
                            Tuple::Free(def->tuple);
                            def->tuple = 0;
                            count--;
                        } else {
                            Tuple *q = def->tuple;
                            if (q)
                                q->ud_link = (Tuple *)1;
                        }
                    } else if (k == 6) {
                        if (!(e->operandFlags & 0x100))
                            continue;
                        Tuple *s = e->src;
                        if (s->kind != 2)
                            continue;
                        InlSym *sym = (InlSym *)s->sym;
                        if (sym->kind != 5)
                            continue;
                        tagARGMAP *def = sym->base->field_34;
                        if (!def->tuple)
                            continue;
                        Tuple::Free(def->tuple);
                        def->tuple = 0;
                        count--;
                    } else if (k == 3) {
                        InlSym *sym = (InlSym *)e->sym;
                        if (sym->kind != 5)
                            continue;
                        tagARGMAP *def = sym->base->field_34;
                        if (!def->tuple)
                            continue;
                        Tuple::Free(def->tuple);
                        def->tuple = 0;
                        count--;
                    }
                }

                if (flag) {
                    outer = cur->next;
                    flag = 0;
                    cur = (Tuple *)cur->inlineList;
                    continue;
                }
            } else if (cur->kind == 0x1a) {
                labels++;
                if (saved)
                    n24++;
            }
            cur = cur->next;
        }
        if (!outer)
            break;
        cur = outer;
        outer = 0;
    }

    *out = saved;
    if (n24 > 1)
        return n528 + 1;
    return n528;
}

// ---- DoInline: copy one candidate's code into the caller ----
struct HashEntry {
    HashEntry *next;                                // 0x0
    tagSYMBOL *sym;                                 // 0x4
    unsigned char field_8;
    char pad_9[3];
    unsigned field_c;                               // 0xc
};
struct tagINL_WARNING {
    tagINL_WARNING *next;                           // 0x0
    char pad_4[8];
};
struct tagTUPLELIST {
    Tuple *first;                                   // 0x0
};

struct tagARC;
enum LG_OPTIONS { LG_MINIMAL = 0 };
enum tagMEMPOOL { MEMPOOL_6 = 6 };

void __fastcall InlCollectCallRegPres(tagBLOCK *, Tuple *, unsigned char);
void __fastcall FgFreeExistingGraph(tagFUNC *);
void __fastcall FgBuildBasicBlocks(tagFUNC *);
void __fastcall FgAddAllArcs(tagFUNC *);
int __fastcall PogoFgAnnotateFlowGraph(tagFUNC *);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
int __fastcall FgNumberArcs(tagFUNC *);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *);
void __fastcall LgBuildLoopGraphMinimal(tagFUNC *, LG_OPTIONS);
char *__fastcall getmem(unsigned, unsigned);
void __fastcall FgWeightGraph(tagFUNC *, tagARC **, int);
void __fastcall freemem(tagMEMPOOL);
tagCANDIDATES *__fastcall GetInlineCandidates(tagFUNC *, int *, int, int, tagTUPLELIST **);
tagFUNC *__fastcall WvmComputeRegisterPressure(tagFUNC *,
    void (__fastcall *)(tagBLOCK *, Tuple *, unsigned char), unsigned char, int);
void __fastcall InlMemorizeCandidateRegPres(tagFUNC *, tagCANDIDATES *);
tagFUNC *__fastcall WvmComputeMaxLifeTimes(tagFUNC *);
int __fastcall ConsiderCandidate(tagCANDIDATES *, tagFUNC *, int, int, long *, unsigned char *, int, int,
                                 tagTUPLELIST **);
void __fastcall InlAddToLocalInlinedPureFunctionList(tagSYMBOL *);
void __fastcall InlCreateWarning(unsigned, int, tagSYMBOL *);
void __fastcall InlFreeAllWarnings(tagINL_WARNING *, tagINL_WARNING **);
void __fastcall WarnForFailedInline(tagSYMBOL *, Tuple *);
unsigned __int64 __fastcall ApproxMulDiv(unsigned __int64, unsigned __int64, unsigned __int64);
int __fastcall SSGetIsExpanding(tagSYMBOL *);

// @ 0x1010b440 open 75% partial: the graph build, the hash lookup and the candidate loop are there; the weighted-size path (ApproxMulDiv on the candidate offsets) and the final size accounting are guessed from the listing.
long __fastcall DoInline(tagFUNC *func, int a, long b, int c, unsigned __int64 d)
{
    int built = 0;
    int flag34 = 0;
    int savedBit = 0;
    tagINL_WARNING *warnHead = 0;
    tagTUPLELIST *tupleList = 0;
    int idx = 0;
    long result = b;

    if (!tls_0.optimizing || tls_0.pogoPhase == 1) {
        built = 0;
    } else {
        FgFreeExistingGraph(func);
        tls_0.field_dc4c = 1;
        FgBuildBasicBlocks(func);
        FgAddAllArcs(func);
        if (tls_0.pogoPhase == 2)
            PogoFgAnnotateFlowGraph(func);
        FgNumberBlocksHelper(func->flowGraph, func->sym, 1);
        FgNumberArcs(func);
        FgFindDominatorsGraph(func->flowGraph);
        LgBuildLoopGraphMinimal(func, LG_MINIMAL);
        FgNumberBlocksHelper(func->flowGraph, func->sym, 1);
        int n = FgNumberArcs(func);
        void **arr = (void **)getmem(6, n * 4);
        for (tagBLOCK *blk = func->flowGraph->firstBlock; blk; blk = *(tagBLOCK **)blk) {
            for (void *s = *(void **)((char *)blk + 0xc); s; s = *(void **)s)
                arr[*(int *)((char *)s + 0x24)] = s;
        }
        FgWeightGraph(func, 0, 0);
        freemem(MEMPOOL_6);
        built = 1;
    }

    tagSYMBOL *sym = func->sym;
    idx = sym->field_28 & 0x3ff;
    HashEntry *e = ((HashEntry **)tls_0.field_858)[idx];
    while (e && e->sym != sym)
        e = e->next;
    savedBit = e ? (e->field_c & 1) : 0;

    e = ((HashEntry **)tls_0.field_858)[idx];
    while (e && e->sym != sym)
        e = e->next;
    if (!e) {
        e = (HashEntry *)getmem(0, 0x18);
        e->sym = sym;
        e->next = ((HashEntry **)tls_0.field_858)[idx];
        ((HashEntry **)tls_0.field_858)[idx] = e;
    }
    e->field_c |= 1;
    if (savedBit) {
        if (tls_0.field_eba0 == 0)
            tls_0.field_eba0 = a;
        flag34 = 1;
    }
    tls_0.field_eba4 = 0;

    int extra = ((c & 1) || (func->field_e4 & 0x4000000)) ? 1 : 0;
    tagCANDIDATES *cand = GetInlineCandidates(func, &idx, extra, built, &tupleList);
    if (tls_0.field_850->field_398 & 2) {
        if (cand) {
            WvmComputeRegisterPressure(func, InlCollectCallRegPres, 0, 0);
            InlMemorizeCandidateRegPres(func, cand);
        }
        func->field_dc = (unsigned char)(unsigned)WvmComputeMaxLifeTimes(func);
    }

    for (; cand; cand = cand->next) {
        Tuple *call = cand->field_4;
        tagSYM *entry;
        {
            Tuple *s = call->src;
            if (s->kind == 4) {
                entry = (tagSYM *)s->field_24;
            } else {
                void *p = *(void **)((char *)s->field_24 + 0xc);
                entry = (tagSYM *)*(void **)((char *)p + 4);
            }
        }
        warnHead = tls_0.warningHead;
        tagINL_WARNING **warnTail = tls_0.warningTail;
        tls_0.warningHead = 0;
        tls_0.warningTail = &tls_0.warningHead;
        tls_0.field_dcbc = call->line;
        if (call->line)
            tls_0.field_dcb0 = call->line + func->field_48;

        int h = *(int *)((char *)entry + 0x28) & 0x3ff;
        HashEntry *q = ((HashEntry **)tls_0.field_858)[h];
        while (q && q->sym != (tagSYMBOL *)entry)
            q = q->next;
        if (d > 0x5f5e100 || (q && (q->field_c & 1))) {
            unsigned __int64 scaled = ApproxMulDiv(d, cand->field_10, cand->field_10);
            cand->field_10 = scaled;
            if (SSGetIsExpanding((tagSYMBOL *)entry) && scaled <= (unsigned __int64)(unsigned)cand->field_10)
                cand->field_10 >>= 1;
        }

        unsigned char ok;
        int r = ConsiderCandidate(cand, func, cand->field_8, (int)tupleList, &result, &ok, a, c, &tupleList);
        if (r) {
            _interlockedbittestandset((long *)((char *)entry + 0x8d), 0);
            tls_0.warningHead = warnHead;
            tls_0.warningTail = warnTail;
            if (!(entry->field_5c & 0x2080))
                InlCreateWarning(6, 0x2c7, (tagSYMBOL *)entry);
            if (!Tuple::QueryCallSsrSideEffect((tagSYMBOL *)entry))
                InlAddToLocalInlinedPureFunctionList((tagSYMBOL *)entry);
        } else {
            InlFreeAllWarnings(warnHead, warnTail);
            WarnForFailedInline((tagSYMBOL *)entry, call);
        }
    }

    if (savedBit && flag34)
        tls_0.field_eba0 = 0;
    return result - b;
}
