// @ 0x100cf970 open 82% regalloc: frame 0x1c vs 0x24 and the call-graph node's field offsets in our build are 2 bytes off ([edi+0x98]/[edi+0xb4] vs [edi+0x96]/[edi+0xb2]); the 2012 calls before the flags update (three different SummarizeFunction overloads, enop_v, ECG passes) are matched by shape only
// WpaBottomUpProcessFunc (wpabu.obj): the per-function bottom-up WPA step - summaries, call-graph
// flags, global sets, range info and the final graph release.
// 2005: MSVC-2005-Decomp/c2/wpabu.c:242.

struct tagBLOCK;
struct tagSBV;
struct tagTUPLIST;
struct tagWPARANGEPARAMINFO;
struct tagCALLGRAPHNODE;
struct tagSYMBOL;
struct tagSYM {
    char field_0[4];
    void *field_4;                                 // 0x04
    unsigned char kind;                            // 0x08
    char field_9[0x3b];
    unsigned char field_44;                        // 0x44
};
struct tagGRAPH {
    tagBLOCK *first;                                // 0x00
};
struct tagBLOCK {
    char field_0[0x1c];
    class Tuple *first;                             // 0x1c
};
struct tagFUNC {
    tagSYMBOL *entry;                               // 0x00
    char field_4[4];
    tagGRAPH *graph;                                // 0x08
    char field_c[0xd8];
    int field_e4;                                   // 0xe4
};
struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;                             // 0x20
    char field_24[0x34];
    tagCALLGRAPHNODE *entry;                        // 0x58
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;                         // 0x00
    char field_4[0x30];
    int field_34;                                  // 0x34
    char field_38[0x5e];
    void *field_96;                                 // 0x96
    char field_9a[0x18];
    unsigned char field_b2;                         // 0xb2
    unsigned char field_b3;                         // 0xb3
    char field_b4[0x48];
    unsigned flags;                                 // 0xfc
};
struct tagGlobalSets {
    tagSBV *refSet;                                // 0x00
    tagSBV *modSet;                                // 0x04
};
struct tagTUPLIST {
    tagTUPLIST *next;                               // 0x00
    class Tuple *t;                                 // 0x04
};

class Tuple {
public:
    void *field_0;                                  // 0x00
    Tuple *next;                                    // 0x04
    int field_8;
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    char field_e[0x10];
    int field_1e;
    char field_22[0xe];
    struct tagSYM *field_28;
    char field_2c[4];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};

namespace TypeSystem {
int DoTypeOptimizations();
}
namespace InterProceduralRestrictAnalysis {
void __fastcall SummarizeFunction(tagFUNC *func);
}
namespace InterProceduralExceptionOptimization {
void __fastcall SummarizeFunction(tagFUNC *func);
}
namespace InterProceduralCrossPointer {
void __fastcall SummarizeFunction(tagFUNC *func);
}
extern int FWvmSafe;
extern int Globopt_flag;
extern tagSBV *WpaModConservativeSummarySideEffect;
extern tagSBV *WpaRefConservativeSummarySideEffect;
extern __declspec(thread) char tls_0[];

void __fastcall WpaBUEnterFunc(tagFUNC *, int);
void enop_v();
void ECGAnalyzeCallInstructions(tagFUNC *);
void ECGExamineFunc(tagFUNC *, tagCALLGRAPHNODE *);
void __fastcall WpaBUSetUnoptimizedCaller(tagCALLGRAPHNODE *);
void __fastcall WpaBUSetCallerInitsCookie(tagCALLGRAPHNODE *);
void __fastcall WpaBUPropagateAlloca(tagCALLGRAPHNODE *);
void __fastcall WpaBUMarkPagedCaller(tagCALLGRAPHNODE *, tagSYM *);
void __fastcall WpaBUMarkCallerPrecision(tagCALLGRAPHNODE *, tagSYM *);
tagSBV *BvAllocPbv(int pool);
void __fastcall WpaBUCollectTupUnaliasedGlobals(tagSYMBOL *e, Tuple *t, tagSBV *modSet,
                                                tagSBV *refSet, int *unknown);
void *getmem(int pool, int size);
void __fastcall WpaBUProcessRanges(tagFUNC *, Tuple *, tagWPARANGEPARAMINFO *);
tagWPARANGEPARAMINFO *__fastcall WpaBUCompressRangeInfo(tagFUNC *, tagWPARANGEPARAMINFO *);
int __fastcall MscNumFormalParameters(tagSYMBOL *);
int __fastcall is_entrypoint_helper(tagSYMBOL *, int);
void __fastcall WpaSbvOrDestructive(tagSBV *, tagSBV *);
void __fastcall FgFreeExistingGraph(tagFUNC *);
void __fastcall WpaBUTryMakeFuncRestrict(tagSYMBOL *, tagTUPLIST *);
void __fastcall WpaBUCollectAlmostRestrictParams(tagFUNC *);
void __fastcall sub_100cc260(tagFUNC *);

void __fastcall WpaBottomUpProcessFunc(tagFUNC *f)
{
    tagSYMBOL *e = f->entry;
    tagCALLGRAPHNODE *cg = e->entry;
    tagTUPLIST *rets = 0;
    Tuple *t;
    int unknown = 0;
    int nparams;
    tagWPARANGEPARAMINFO *ranges;
    tagSBV *modSet;
    tagSBV *refSet;

    InterProceduralRestrictAnalysis::SummarizeFunction(f);
    WpaBUEnterFunc(f, 0);
    InterProceduralExceptionOptimization::SummarizeFunction(f);
    enop_v();
    InterProceduralCrossPointer::SummarizeFunction(f);
    cg->flags = (cg->flags & ~8) | 4;
    if (TypeSystem::DoTypeOptimizations()) {
        ECGAnalyzeCallInstructions(f);
        ECGExamineFunc(f, cg);
        cg->flags ^= ((f->field_e4 << 8) ^ cg->flags) & 0x200;
        if (!(cg->field_b2 & 0x10) && *(int *)(tls_0 + 8 + 0xdce4) == 0 && FWvmSafe == 0) {
            if (!(cg->field_b2 & 0x80)) {
                if (f->field_e4 & 4)
                    WpaBUSetCallerInitsCookie(cg);
                else if (f->field_e4 & 0x1000)
                    cg->field_b3 |= 1;
                else
                    WpaBUPropagateAlloca(cg);
            }
        }
        WpaBUMarkPagedCaller(cg, 0);
        WpaBUMarkCallerPrecision(cg, 0);
        modSet = BvAllocPbv(0x12);
        *(unsigned char *)((char *)modSet + 4) = 0x12;
        refSet = BvAllocPbv(0x12);
        *(unsigned char *)((char *)refSet + 4) = 0x12;
        for (t = f->graph->first->first; t; t = t->next) {
            if (!(t->flags & 1))
                continue;
            WpaBUCollectTupUnaliasedGlobals(e, t, modSet, refSet, &unknown);
            if (t->kind == 0xf && t->src) {
                tagTUPLIST *n = (tagTUPLIST *)getmem(0x13, 8);
                n->next = rets;
                n->t = t;
                rets = n;
            }
        }
        ((tagGlobalSets *)cg->field_96)->refSet = refSet;
        ((tagGlobalSets *)cg->field_96)->modSet = modSet;
        cg->field_b2 ^= ((unsigned char)(unknown << 2) ^ cg->field_b2) & 4;
        nparams = MscNumFormalParameters(e);
        ranges = (tagWPARANGEPARAMINFO *)getmem(0x13, nparams * 8 + 8);
        for (t = f->graph->first->first; t; t = t->next) {
            if (!(t->flags & 1))
                continue;
            Tuple *d = t->dst;
            if (d && d->kind == 1) {
                struct tagSYM *b = *(struct tagSYM **)((char *)d->field_28 + 0xc);
                if (b->field_4 != 0 && b->kind == 5)
                    b->field_44 |= 8;
            }
            WpaBUProcessRanges(f, t, ranges);
        }
        cg->field_34 = (int)WpaBUCompressRangeInfo(f, ranges);
        if ((is_entrypoint_helper(e, 1) == 0 && (e->field_20 & 0x2000)) ||
            (cg->field_b2 & 3) || (f->field_e4 & 0x800)) {
            if (WpaModConservativeSummarySideEffect != 0)
                WpaSbvOrDestructive(WpaModConservativeSummarySideEffect, modSet);
            if (WpaRefConservativeSummarySideEffect != 0)
                WpaSbvOrDestructive(WpaRefConservativeSummarySideEffect, refSet);
        }
        WpaBUTryMakeFuncRestrict(e, rets);
        WpaBUCollectAlmostRestrictParams(f);
        if (Globopt_flag && !FWvmSafe)
            FgFreeExistingGraph(f);
    }
}




