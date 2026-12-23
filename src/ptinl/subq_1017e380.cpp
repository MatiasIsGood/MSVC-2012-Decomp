// PtInlFinishInlinee (ptinl.obj): replaces the body of f by the inlinee's entry part.
#include "tuple.h"

struct tagBLOCK;
struct tagBLOCKLIST;
struct tagGRAPH;
struct tagSYM;

struct tagBLOCK {
    tagBLOCK *next;             // 0
    char field_4[0x14];
    unsigned flags;             // 0x18
    char field_1c[0x10];
    Tuple *first;               // 0x2c? (kept as a byte offset below)
};
struct tagBLOCKLIST {
    tagBLOCK *block;            // 0
    tagBLOCKLIST *next;         // 4
    int f08;                    // 8
};
struct GraphTail { char field_0[4]; tagBLOCK **slot; };
struct tagGRAPH {
    tagBLOCK *first;            // 0
    GraphTail *tailRec;         // 4
};
struct tagFUNC {
    tagBLOCK *entry;            // 0
    tagSYM *retSym;             // 4
    tagGRAPH *fg;               // 8
};
struct tagSYM {
    char field_0[0x20];
    unsigned key;               // 0x20
};

struct tagBV;
tagBV *BvAllocPbv(int pool);
void SbvSetBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
void __fastcall PtInlCodeMotion(tagFUNC *, tagBLOCKLIST **, unsigned long *);
void __fastcall PtInlFindRemainderParams(tagFUNC *, tagBLOCKLIST *, tagBV *, tagBV *);
bool __fastcall SSGetEEAlwaysPartialInline(tagBLOCK *);
tagSYM *__fastcall SSGetBESym(tagSYM *);
void __fastcall LgFreeReachInfoGraph(tagGRAPH *);
void __fastcall GrInitUnvisited(tagGRAPH *);
void __fastcall GrInitUnvisited2(tagGRAPH *);
void __fastcall FgNumberBlocksHelper(tagGRAPH *, tagBLOCK *, int);
void __fastcall LgFindReachableGraph(tagGRAPH *);
void __fastcall PogoInlineDecodeInlineeShape(tagFUNC *, void *, tagBLOCKLIST **, unsigned long *);
tagBLOCK *__fastcall PtInlNewEntryBlock(tagFUNC *, tagBLOCKLIST *);
void __fastcall PtInlGenCall(tagFUNC *, tagBLOCK *, Tuple *, tagBV *, tagBV *, unsigned long, int, int);
tagBLOCKLIST *__fastcall PtInlFindInRealEntryList(tagBLOCKLIST *, tagBLOCKLIST **);
void __fastcall PtInlClearFuncAttribs(tagFUNC *);
void __fastcall PtInlDeleteBlock(tagFUNC *, tagBLOCK *, Tuple **, int);
void __fastcall PtInlKeepBlock(tagFUNC *, tagBLOCK *, Tuple *, int);

struct PtInlTls {
    char pad[0x1073c];
    int profileState;            // 0x1073c
};
extern __declspec(thread) PtInlTls tls_0;
extern int tls_index;

static __forceinline tagBV *NewSet(int pool)
{
    tagBV *set = BvAllocPbv(pool);
    *((char *)set + 4) = (char)pool;
    return set;
}

// @ 0x1017e380 open 92% regalloc: frame 0x18 vs 0x14 and different slot assignment for list/f/tls (the original keeps list at [ebp-0x10], f at [ebp-8], tls at [ebp-0xc]), a/b land in ebx/edi here vs ebx/slot there, and the Pogo remap path is a guess 92%
void __fastcall PtInlFinishInlinee(tagFUNC *f, tagBLOCKLIST *list, unsigned long mask, Tuple *call)
{
    if (tls_0.profileState == 0)
        PtInlCodeMotion(f, &list, &mask);
    tagBV *a = NewSet(9);
    tagBV *b = NewSet(9);
    if (SSGetEEAlwaysPartialInline(f->entry)) {
        PtInlFindRemainderParams(f, list, a, b);
    } else {
        if (f->retSym != 0)
            SbvSetBit(a, SSGetBESym(f->retSym)->key);
        Tuple *entryT = Tuple::FindNext(*(Tuple **)((char *)f->fg->first + 0x1c), 0x17);
        for (Tuple *fm = *(Tuple **)((char *)entryT + 0x2c); fm; fm = fm->next)
            SbvSetBit(a, fm->sym->key);
    }
    tagBLOCKLIST *decoded = 0;
    if (tls_0.profileState == 2) {
        LgFreeReachInfoGraph(f->fg);
        GrInitUnvisited(f->fg);
        GrInitUnvisited2(f->fg);
        FgNumberBlocksHelper(f->fg, f->entry, 1);
        LgFindReachableGraph(f->fg);
        decoded = 0;
        unsigned long cnt = 0;
        PogoInlineDecodeInlineeShape(f, *(void **)((char *)call + 0x28), &decoded, &cnt);
    }
    int idx = 0;
    for (tagBLOCKLIST *e = list; e; e = e->next) {
        int gen = 1;
        if (tls_0.profileState == 2) {
            gen = 0;
            if (decoded == 0)
                break;
            if (e->block == decoded->block) {
                e->f08 = decoded->f08;
                decoded = decoded->next;
                gen = 1;
            } else {
                tagBLOCKLIST *p = PtInlFindInRealEntryList(decoded, &decoded);
                if (p == 0)
                    gen = 0;
                else
                    gen = 1;
            }
        }
        if (gen) {
            tagBLOCK *nb = PtInlNewEntryBlock(f, e);
            nb->flags |= 1;
            PtInlGenCall(f, nb, call, a, b, mask, idx, e->f08);
        }
        idx++;
    }
    PtInlClearFuncAttribs(f);
    Tuple *pending = 0;
    tagBLOCK *last = *(tagBLOCK **)*(char **)((char *)f->fg->tailRec + 4);
    for (tagBLOCK *blk = f->fg->first->next; blk != last;) {
        tagBLOCK *next = blk->next;
        if ((blk->flags & 1) == 0) {
            PtInlDeleteBlock(f, blk, &pending, 0);
        } else {
            PtInlKeepBlock(f, blk, pending, 0);
            pending = 0;
        }
        blk = next;
    }
    SbvFree(a);
    SbvFree(b);
}
