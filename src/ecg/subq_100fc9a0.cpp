// @ 0x100fc9a0 open 73% frame: the original reserves 0x1c where this build reserves 0x18; the worklist loop is rotated here (the original tests list::empty() at the top) and the original's pop uses list<Tuple*>::erase with the pool-7 list, while this draft models the front item as an 8-byte WorkItem. The later passes (vftable candidate loop, UniqueizeVirtualCallees loop) are present but their register/section layout differs.
#include <list>
#include "pool.h"

struct tagCALLGRAPHNODE;
struct tagBV;
struct tagSYMBOL;
struct tagSYMLIST {
    tagSYMLIST *next;          // 0x00
    tagSYMBOL *sym;            // 0x04
};
struct tagSYMBOL {
    unsigned field_0;          // 0x00
    tagSYMBOL *field_4;        // 0x04
    unsigned short field_8;    // 0x08
    char field_a[2];
    tagSYMBOL *field_c;        // 0x0c
    char field_10[0x14];
    tagSYMBOL *field_24;       // 0x24
    char field_28[0x30];
    void *field_58;            // 0x58
};
struct WorkItem {
    tagSYMBOL *sym;            // 0x00
    tagSYMBOL *sym2;           // 0x04
};
typedef std::list<WorkItem, UTCPoolAllocator<41, WorkItem> > WorkList;
enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;    // 0x00
    tagSYMBOL *field_4;        // 0x04
    char field_8[0x50];
    void *field_58;            // 0x58
    char field_5c[0x34];
    unsigned field_90;         // 0x90
    char field_94[0x1f];
    unsigned char field_b3;    // 0xb3
    char field_b4[0x48];
    unsigned field_fc;         // 0xfc
};

extern tagCALLGRAPHNODE *CGnodes;

template<int Pool, class T, class Alloc> T *Allocate(Alloc &&a);
tagBV *__fastcall BvAllocPbv(unsigned bits);
unsigned char __fastcall SbvTestAndSetBit(tagBV *, unsigned);
void __fastcall freemem(tagMEMPOOL pool);
void __fastcall ECGAddToWorkList(WorkList &, tagSYMBOL *, tagCALLGRAPHNODE *);
void __fastcall ECGProcessDirectCalls(tagCALLGRAPHNODE *, WorkList &);
void __fastcall ECGBuildVirtualCalleeMap(tagCALLGRAPHNODE *, WorkList &, int *);
int __fastcall IsConstructor(tagSYMBOL *);
tagSYMBOL *__fastcall ClassOf(tagSYMBOL *);
tagCALLGRAPHNODE *__fastcall ECGGetFunctionSymbolNode(tagSYMBOL *);
void __fastcall ECGAddTemporaryVirtualCallee(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *, tagSYMBOL *, unsigned short);
void __fastcall ECGAddUnknownVirtualCallee(tagCALLGRAPHNODE *, unsigned short);
int __fastcall ECGIsBaseClassConstructorVftableCandidate(tagSYMBOL *, tagBV *);
void __fastcall ECGUpdateConstructorVftableCallTargets(tagCALLGRAPHNODE *, int);
void __fastcall ECGUniqueizeVirtualCallees(tagCALLGRAPHNODE *);
void __fastcall ECGInvasionAnalysisPartOne();

void __fastcall ECGBuildExtendedCallGraph(tagSYMLIST *list)
{
    tagBV *bv = BvAllocPbv(41);
    *(unsigned char *)((char *)bv + 4) = 41;
    WorkList *worklist = Allocate<41, WorkList>(0);
    int field8 = 0;

    for (tagCALLGRAPHNODE *n = CGnodes; n; n = n->next) {
        n->field_fc &= ~0xc;
        n->field_90 &= 0x80000000;
    }
    for (tagSYMLIST *s = list; s; s = s->next)
        ECGAddToWorkList(*worklist, s->sym, 0);

    while (!worklist->empty()) {
        WorkItem item = worklist->front();
        worklist->pop_front();
        tagSYMBOL *sym = item.sym;
        tagCALLGRAPHNODE *node = (tagCALLGRAPHNODE *)sym->field_58;
        if (node->field_fc & 0xc)
            continue;
        node->field_fc = (node->field_fc & ~8) | 4;
        if (node->field_b3 & 8)
            continue;
        ECGProcessDirectCalls(node, *worklist);
        ECGBuildVirtualCalleeMap(node, *worklist, &field8);
        freemem((tagMEMPOOL)8);
        if (!sym)
            continue;
        if (!IsConstructor(sym)) {
            ECGAddUnknownVirtualCallee(node, sym->field_8);
            continue;
        }
        tagSYMBOL *cls = ClassOf(sym);
        if (SbvTestAndSetBit(bv, cls->field_0))
            continue;
        for (tagSYMBOL *m = cls->field_24; m; m = m->field_c) {
            tagCALLGRAPHNODE *fn = ECGGetFunctionSymbolNode(m->field_4);
            if (!fn)
                continue;
            ECGAddTemporaryVirtualCallee((tagCALLGRAPHNODE *)m->field_0, fn, m->field_4, m->field_8);
            if (!(fn->field_fc & 0xc))
                break;
        }
    }
    freemem((tagMEMPOOL)41);
    for (tagCALLGRAPHNODE *n = CGnodes; n; n = n->next) {
        int r = ECGIsBaseClassConstructorVftableCandidate(n->field_4, bv);
        if (r)
            ECGUpdateConstructorVftableCallTargets(n, r);
    }
    freemem((tagMEMPOOL)8);
    for (tagCALLGRAPHNODE *n = CGnodes; n; n = n->next)
        ECGUniqueizeVirtualCallees(n);
    freemem((tagMEMPOOL)42);
    ECGInvasionAnalysisPartOne();
}
