// @ 0x1017f360 open 95% frame: the original has a 12-byte local frame (sub esp,0xc) and duplicated out-of-line fixpoint tails; ours uses 8 bytes of pushes. Loops match the 2005 reference structure (4 fixpoint loops over flags&2 backward / flags&1 forward)
// PtInlIterateParamSets: iterate the four dataflow problems of the partial inliner to a
// fixpoint (remainder liveness backwards, inlinee-side reach forwards, address-taken sets,
// remainder out sets).
#include "tuple.h"

struct tagBV;
struct tagBLOCK;
struct tagGRAPH;

struct tagEDGE {
    tagEDGE *nextSucc;   // 0
    tagEDGE *nextPred;   // 4
    tagBLOCK *src;       // 8
    tagBLOCK *dst;       // 0xc
};
struct tagBLOCK {
    tagBLOCK *next;        // 0
    tagBLOCK *prev;        // 4
    tagEDGE *preds;        // 8
    tagEDGE *succs;        // 0xc
    char field_10[8];      // 0x10
    unsigned char flags;   // 0x18
    char field_19[0x13];   // 0x19
    tagBV *inlUse;         // 0x2c
    tagBV *rmdUse;         // 0x30
    tagBV *rmdDef;         // 0x34
    char field_38[4];      // 0x38
    tagBV *inlIn;          // 0x3c
    tagBV *inlAddr;        // 0x40
    tagBV *rmdOut;         // 0x44
    tagBV *rmdIn;          // 0x48
};
struct tagGRAPH {
    tagBLOCK *first;       // 0
    tagBLOCK *last;        // 4
};
struct tagFUNC {
    char field_0[8];
    tagGRAPH *fg;          // 8
};

tagBV *BvAllocPbv(int pool);
tagBV *SbvCreateFrom(tagBV *);
void SbvFreeList(tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
bool SbvCmp(tagBV *, tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvFree(tagBV *);

void __fastcall PtInlIterateParamSets(tagFUNC *func)
{
    tagGRAPH *fg = func->fg;
    tagBLOCK *g;
    for (g = fg->first; g; g = g->next) {
        if (g->flags & 2)
            g->rmdIn = SbvCreateFrom(g->rmdUse);
        if (g->flags & 1)
            g->inlIn = SbvCreateFrom(g->inlUse);
    }
    tagBV *tmp = BvAllocPbv(9);
    *((char *)tmp + 4) = 9;
    int changed;
    do {
        changed = 0;
        for (g = fg->last; g; g = g->prev) {
            if (!(g->flags & 2))
                continue;
            SbvFreeList(tmp);
            for (tagEDGE *e = g->succs; e; e = e->nextSucc)
                SbvOr(tmp, e->dst->rmdIn);
            SbvMinus(tmp, g->rmdDef);
            SbvOr(tmp, g->rmdUse);
            if (!SbvCmp(tmp, g->rmdIn)) {
                SbvCopy(g->rmdIn, tmp);
                changed = 1;
            }
        }
    } while (changed);
    do {
        changed = 0;
        for (g = fg->first; g; g = g->next) {
            if (!(g->flags & 1))
                continue;
            SbvFreeList(tmp);
            for (tagEDGE *p = g->preds; p; p = p->nextPred)
                if (p->src->flags & 1)
                    SbvOr(tmp, p->src->inlIn);
            SbvMinus(tmp, g->rmdOut);
            SbvOr(tmp, g->inlUse);
            if (!SbvCmp(tmp, g->inlIn)) {
                SbvCopy(g->inlIn, tmp);
                changed = 1;
            }
        }
    } while (changed);
    do {
        changed = 0;
        for (g = fg->first; g; g = g->next) {
            if (!(g->flags & 1))
                continue;
            SbvFreeList(tmp);
            for (tagEDGE *p = g->preds; p; p = p->nextPred)
                if (p->src->flags & 1)
                    SbvOr(tmp, p->src->inlIn);
            SbvOr(tmp, g->inlAddr);
            if (!SbvCmp(tmp, g->inlAddr)) {
                SbvCopy(g->inlAddr, tmp);
                changed = 1;
            }
        }
    } while (changed);
    do {
        changed = 0;
        for (g = fg->last; g; g = g->prev) {
            if (!(g->flags & 2))
                continue;
            SbvFreeList(tmp);
            for (tagEDGE *e = g->succs; e; e = e->nextSucc)
                SbvOr(tmp, e->dst->rmdOut);
            SbvOr(tmp, g->rmdOut);
            if (!SbvCmp(tmp, g->rmdOut)) {
                SbvCopy(g->rmdOut, tmp);
                changed = 1;
            }
        }
    } while (changed);
    SbvFree(tmp);
}

