// One-time initialisation of the vectoriser's per-thread state.
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0, MEMPOOL_9 = 9 };

struct tagBLOCK;
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    char pad[8];
    tagFLOWGRAPH *graph;
    void *field_c;
};

struct tagBV { char pad[4]; unsigned char pool; };

void __fastcall sub_100b7390(tagFUNC *);
void __fastcall FgFindForwardPostDominators(tagFUNC *);
void __fastcall LurClearVisited(tagFUNC *);
void __fastcall GdfInitFlowGraph(tagFUNC *, int);
tagBV *__fastcall GdfCalcUserNonEquivBaseSyms(tagMEMPOOL);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall GdfLiveVariableAnalysis(tagBLOCK *, tagBLOCK *);
void __fastcall sub_10087460(tagFUNC *, void *, void *);
void __fastcall sub_10087490();
void __fastcall VNF_ConstructDoLoopGraph(tagFUNC *, unsigned char);
void __fastcall VNF_InitStmtForm(tagFUNC *);

extern __declspec(thread) tagBV *tls_dd74, *tls_de14, *tls_de1c, *tls_de20, *tls_de30;
struct FormFlags {
    unsigned char field_0, field_1, field_2, field_3;
};
extern __declspec(thread) FormFlags tls_f5ac;
extern __declspec(thread) unsigned tls_f5bc;

static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(MEMPOOL_9);
    set->pool = MEMPOOL_9;
    return set;
}

// @ 0x10164c60 forced frame align pad; conv ?GdfCalcUserNonEquivBaseSyms@@YIPAUtagBV@@W4tagMEMPOOL@@@Z dead=0; order 0 7 < 8
void __fastcall VNF_Init(tagFUNC *func)
{
    tls_f5ac.field_0 = 1;
    tls_f5ac.field_1 = 1;
    tls_f5ac.field_2 = 1;
    tls_f5ac.field_3 = 1;
    tls_f5bc = 0;
    sub_100b7390(func);
    FgFindForwardPostDominators(func);
    LurClearVisited(func);
    GdfInitFlowGraph(func, 1);
    tls_dd74 = GdfCalcUserNonEquivBaseSyms(MEMPOOL_DEFAULT);
    tls_de20 = NewSet();
    tls_de1c = NewSet();
    tls_de14 = NewSet();
    tls_de30 = NewSet();
    GdfLiveVariableAnalysis(func->graph->first, func->graph->last);
    sub_10087460(func, func->field_c, sub_10087490);
    sub_100b7390(func);
    VNF_ConstructDoLoopGraph(func, 1);
    tls_f5ac.field_0 = 0;
    tls_f5ac.field_1 = 0;
    tls_f5ac.field_2 = 0;
    tls_f5ac.field_3 = 0;
    VNF_InitStmtForm(func);
}
