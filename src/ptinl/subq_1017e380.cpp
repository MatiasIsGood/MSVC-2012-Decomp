// PtInlFinishInlinee (ptinl.obj): replace the body of f with the entry part of
// the inlinee, putting a call of the remainder at every exit of the shape.
// Adapted from the 2005 source (ptinl.c, PtInlFinishInlinee) to the 17.00 code.

#include "sym.h"
#include "ptinl.h"

enum tagMEMPOOL { InnerLoopPool = 9 };

struct tagBV {
    void *nodes;                    // +0
    unsigned char pool;             // +4
};

struct tagBLOCK {
    tagBLOCK *next;                 // +0
    tagBLOCK *prev;                 // +4
    void *incoming;                 // +8
    void *outgoing;                 // +0xc
    char field_10[8];               // +0x10
    unsigned flags;                 // +0x18
    Tuple *first;                   // +0x1c
    Tuple *end;                     // +0x20
    char field_24[0x18];            // +0x24
    tagBV *field_3c;                // +0x3c
    tagBV *field_40;                // +0x40
    tagBV *field_44;                // +0x44
    tagBV *field_48;                // +0x48
};

struct tagFG {
    tagBLOCK *first;                // +0
    tagBLOCK *last;                 // +4
};

struct tagFUNC {
    Tuple *entry;                   // +0
    tagSYM *retSym;                 // +4
    tagFG *fg;                      // +8
};

extern __declspec(thread) int tls_1073c;     // PogoFlag

tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvFree(tagBV *);
void __fastcall PtInlCodeMotion(tagFUNC *, tagBLOCKLIST **, unsigned long *);
int __fastcall SSGetEEAlwaysPartialInline(Tuple *);
void __fastcall PtInlFindRemainderParams(tagFUNC *, tagBLOCKLIST *, tagBV *, tagBV *);
tagSYM *__fastcall SSGetBESym(tagSYM *);
void __fastcall LgFreeReachInfoGraph(tagFG *);
void __fastcall GrInitUnvisited(tagFG *);
void __fastcall GrInitUnvisited2(tagFG *);
void __fastcall FgNumberBlocksHelper(tagFG *, Tuple *, int);
void __fastcall LgFindReachableGraph(tagFG *);
void __fastcall PogoInlineDecodeInlineeShape(tagFUNC *, void *, tagBLOCKLIST **, unsigned long *);
void __fastcall PtInlClearFuncAttribs(tagFUNC *);
tagBLOCK *__fastcall PtInlNewEntryBlock(tagFUNC *, tagBLOCKLIST *);
void __fastcall PtInlGenCall(tagFUNC *, tagBLOCK *, Tuple *, tagBV *, tagBV *, unsigned long, int, int);
void __fastcall PtInlDeleteBlock(tagFUNC *, tagBLOCK *, Tuple **, int);
void __fastcall PtInlKeepBlock(tagFUNC *, tagBLOCK *, Tuple *, int);

// @ 0x1017e380 open 86%
void __fastcall PtInlFinishInlinee(tagFUNC *f, tagBLOCKLIST *list, unsigned long mask, Tuple *call)
{
    tagBV *a;
    tagBV *b;
    tagBLOCKLIST *e;
    tagBLOCKLIST *decoded = 0;
    unsigned long cnt = 0;
    tagBLOCK *blk;
    tagBLOCK *last;
    Tuple *pending;
    int idx;

    if (tls_1073c == 0)
        PtInlCodeMotion(f, &list, &mask);
    a = BvAllocPbv(InnerLoopPool);
    a->pool = InnerLoopPool;
    b = BvAllocPbv(InnerLoopPool);
    b->pool = InnerLoopPool;
    if (SSGetEEAlwaysPartialInline(f->entry)) {
        PtInlFindRemainderParams(f, list, a, b);
    } else {
        if (f->retSym != 0)
            SbvSetBit(a, SSGetBESym(f->retSym)->field_20);
        Tuple *entryT = Tuple::FindNext(((tagBLOCK *)f->fg->first)->first, 0x17);
        for (Tuple *fm = entryT->parameters; fm != 0; fm = fm->next)
            SbvSetBit(a, fm->sym->field_20);
    }
    if (tls_1073c == 2) {
        LgFreeReachInfoGraph(f->fg);
        GrInitUnvisited(f->fg);
        GrInitUnvisited2(f->fg);
        FgNumberBlocksHelper(f->fg, f->entry, 1);
        LgFindReachableGraph(f->fg);
        decoded = 0;
        cnt = 0;
        PogoInlineDecodeInlineeShape(f, (void *)call->field_28, &decoded, &cnt);
    }
    idx = 0;
    for (e = list; e != 0; e = e->next) {
        int gen = 1;
        if (tls_1073c == 2) {
            if (decoded == 0)
                break;
            if (!PtInlFindInRealEntryList(e, &decoded))
                gen = 0;
        }
        if (gen) {
            tagBLOCK *nb = PtInlNewEntryBlock(f, e);
            nb->flags |= 1;
            PtInlGenCall(f, nb, call, a, b, mask, idx, e->field_8);
        }
        idx++;
    }
    PtInlClearFuncAttribs(f);
    last = (tagBLOCK *)f->fg->last;
    pending = 0;
    for (blk = (tagBLOCK *)f->fg->first->next; blk != last; ) {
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
