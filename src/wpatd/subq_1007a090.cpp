// wpatd: whole-program analysis of assembly conservativeness.
// @ 0x1007a090 open 94% layout: the profile moved the trackable/entry-point generation blocks out of line and orders the pool loop differently; TLS base load order and two custom-ABI pushes also differ 94%

struct Tuple;
struct tagBLOCK;
struct tagFLOWGRAPH;
struct tagSYM;
struct tagSYMBOL;
struct tagSYMLIST;
struct tagBV;
enum tagMEMPOOL { MEMPOOL_9 = 9 };
struct SSR_FUNC;
struct CGNODE;
struct SYM;
struct SYMPOOL;
struct BESYMTAB;
struct BESYMLIST;

class ValidateNoWorkerWrite;
class ValidateNoWorkerAccess;
template<class T, class V> class AccessControlled { public: T value; operator T() const { return value; } };

struct tagBLOCK {
    tagBLOCK *next;                 // 0x0
    char pad_4[0x18];
    Tuple *first;                   // 0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x0
    tagBLOCK *last;                 // 0x4
};

struct tagFUNC {
    SSR_FUNC *entry;                // 0x0
    void *field_4;                  // 0x4
    tagFLOWGRAPH *graph;            // 0x8
};

struct CGNODE {
    char pad_0[0xb2];
    unsigned char field_b2;         // 0xb2
    char pad_b3[0xfc - 0xb3];
    unsigned flags;                 // 0xfc
};

struct SSR_FUNC {
    char pad_0[0x58];
    CGNODE *cg;                     // 0x58
};

struct tagSYM {
    char pad_0[4];
    void *field_4;                  // 0x4: the symbol's SSR
    unsigned char kind;             // 0x8
    unsigned char fl5;              // 0x9
    unsigned char fl6;              // 0xa
    char pad_b;
    tagSYM *base;                   // 0xc
    tagSYM *equivNext;              // 0x10
    char pad_14[0x24];
    void *field_38;                 // 0x38
    char pad_3c[4];
    void *field_40;                 // 0x40
    char pad_44[0x20];
};

struct SYMPOOL {
    SYMPOOL *next;                  // 0x0
    tagSYM *bump;                   // 0x4
    char pad_8[4];
    tagSYM slot[1];                 // 0xc
};

struct BESYMTAB {
    char pad_0[0x10];
    SYMPOOL *poolHead;              // 0x10
};

struct tagBV {
    char pad_0[4];
    unsigned char pool;             // 0x4
};

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerAccess> WpaEntryPointsBeingAddrTaken;
extern AccessControlled<tagBV *, ValidateNoWorkerAccess> WpaInitializedTrackableGlobals;

tagBV *BvAllocPbv(tagMEMPOOL pool);
void WpaTDCollectOriginallyRefdScalars(tagFUNC *func, Tuple *t, tagBV *refs);
int __fastcall WpaEntryIsTrackable(void *entry);int __fastcall is_entrypoint_helper(tagSYMBOL *sym, int flag);
void WpaKillImplicitConstGlobs(tagSYMBOL *function, tagBV *known);
void __fastcall SbvFree(tagBV *bv);
void WpaInitialOptsAndSetup(tagFUNC *f, int a, int b, int c);
int __fastcall WpaSymCanBeRestrict(tagSYM *sym);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *sym, unsigned value);
int OptFuncExpr(tagFUNC *f, int pass);
void WpaTDEnterTupList(tagFUNC *f, Tuple *t, BESYMLIST **list);
void WpaTDPrepareSSA(tagFUNC *f, BESYMLIST *tracked);
void SsaOptimize(tagFUNC *, int, int, int, int, int, int);
void SsaPrunePhis(tagFUNC *);
void WpaTDCollectSSABasedInfo(tagFUNC *, int, int, int, int);
void WpaGenConstParamInfoUse(tagFUNC *f);
void WpaGenConstGlobInfoUse(tagFUNC *f);
int WpaSymbolIsListMember(tagSYMLIST *list, tagSYMBOL *symbol);
void WpaGenEntryPointConstGlobInfoUse(tagFUNC *func, tagBV *globals);

void __fastcall WpaTDEnterFunc(tagFUNC *f)
{
    SSR_FUNC *e = f->entry;
    CGNODE *cg = e->cg;
    BESYMLIST *tracked = 0;

    cg->flags = (cg->flags & ~8u) | 4;
    tagBV *scalars = BvAllocPbv(MEMPOOL_9);
    scalars->pool = 9;
    WpaTDCollectOriginallyRefdScalars(f, f->graph->first->first, scalars);
    if ((cg->field_b2 & 3) == 0) {
        if (WpaEntryIsTrackable(e)) {
            if (PogoMasterFlag != 1)
                WpaGenConstParamInfoUse(f);
            WpaGenConstGlobInfoUse(f);
        } else if (is_entrypoint_helper((tagSYMBOL *)e, 1)) {
            if (!WpaSymbolIsListMember(WpaEntryPointsBeingAddrTaken, (tagSYMBOL *)e))
                WpaGenEntryPointConstGlobInfoUse(f, WpaInitializedTrackableGlobals);
        }
    }
    WpaKillImplicitConstGlobs((tagSYMBOL *)e, scalars);
    SbvFree(scalars);

    char *tls = *(char **)(__readfsdword(0x2c) + (unsigned)tls_index * 4);
    WpaInitialOptsAndSetup(f, 1, *(int *)(tls + 0x1073c) == 0, 0);
    BESYMTAB *tab = *(BESYMTAB **)(tls + 0x11534);
    for (SYMPOOL *pool = tab->poolHead; pool != 0; pool = pool->next) {
        for (tagSYM *s = &pool->slot[0]; s < pool->bump; s++) {
            if (s->kind == 0x10)
                continue;
            tagSYM *base = s->base;
            s->field_40 = 0;
            s->field_38 = 0;
            tagSYMBOL *ssr = (tagSYMBOL *)base->field_4;
            if (ssr == 0)
                continue;
            if (!(s->fl5 & 2)) {
                if (!WpaSymCanBeRestrict(s) && *(unsigned char *)((char *)ssr + 0x34) == 1)
                    SSSetIsWpaNoRestrict(ssr, 1);
            } else {
                for (tagSYM *m = base; m != 0; m = m->equivNext)
                    m->fl6 |= 0x80;
            }
        }
    }
    if (PogoMasterFlag != 1 && *(int *)(tls + 0xdcf4) != 0 && FWvmSafe == 0)
        OptFuncExpr(f, 2);
    WpaTDEnterTupList(f, f->graph->first->first, &tracked);
    if (*(int *)(tls + 0xdcf4) != 0 && FWvmSafe == 0) {
        WpaTDPrepareSSA(f, tracked);
        SsaOptimize(f, 0, 1, 0, 0, 0, 0);
        SsaPrunePhis(f);
    }
    WpaTDCollectSSABasedInfo(f, 1, 1, 1, 1);
}
