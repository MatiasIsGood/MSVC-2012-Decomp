// build: /Zc:wchar_t-
// GdfCalcLiveDead from globdf.obj: solve the live/dead dataflow backwards until nothing changes.
#include "gdf.h"

struct tagEDGE {
    tagEDGE *next_succ;                            // 0x00
    tagEDGE *next_pred;                            // 0x04
    tagBLOCK *src;                                 // 0x08
    tagBLOCK *dst;                                 // 0x0c
};

struct tagGDFBLK {
    tagBV *liveIn;                                 // 0x00
    tagBV *liveGen;                                // 0x04
    tagBV *liveKill;                               // 0x08
    tagBV *liveOut;                                // 0x0c
    tagBV *deadIn;                                 // 0x10
    tagBV *deadGen;                                // 0x14
    tagBV *deadKill;                               // 0x18
    tagBV *deadOut;                                // 0x1c
};

struct tagLOOP {
    char pad_0[0x4c];
    unsigned flags;                                // 0x4c
};

struct tagBLOCK {
    char pad_0[4];
    tagBLOCK *prev;                                // 0x04 (n.prev)
    tagEDGE *preds;                                // 0x08
    tagEDGE *succs;                                // 0x0c
    char pad_10[0x18 - 0x10];
    unsigned flags;                                // 0x18 (n.flags)
    char pad_1c[0x24 - 0x1c];
    tagGDFBLK g;                                   // 0x24
    char pad_44[0xac - 0x44];
    tagLOOP *loop;                                 // 0xac
    char pad_b0[0xb8 - 0xb0];
    int number;                                    // 0xb8
};

#define GB(b) (&(b)->g)
#define GNF_SHARE_OUT 0x200000

extern tagBV *GdfUserNonEquivBaseSyms;
tagBV *__fastcall SbvCreateFrom(tagBV *);
int __fastcall SbvCmp(tagBV *, tagBV *);

// out = gen | (in - kill); *changed = (out changed) unless it was already set
static __forceinline void SbvCalcDataFlow(tagBV *out, tagBV *gen, tagBV *in, tagBV *kill, char *changed)
{
    if (*changed == 0) {
        tagBV *old = SbvCreateFrom(out);
        SbvCopy(in, out);
        SbvMinus(kill, out);
        SbvOr(gen, out);
        *changed = !SbvCmp(old, out);
        SbvFree(old);
    } else {
        SbvCopy(in, out);
        SbvMinus(kill, out);
        SbvOr(gen, out);
    }
}

static __forceinline void GdfUpdateLiveDead(tagBLOCK *b, unsigned char *changed)
{
    tagGDFBLK *g = GB(b);
    tagEDGE *e = b->succs;

    if (e && !(b->flags & GNF_SHARE_OUT)) {
        SbvCopy(GB(e->dst)->liveIn, g->liveOut);
        SbvCopy(GB(e->dst)->deadIn, g->deadOut);
        for (e = e->next_succ; e; e = e->next_succ) {
            SbvOr(GB(e->dst)->liveIn, g->liveOut);
            SbvAnd(GB(e->dst)->deadIn, g->deadOut);
        }
    }
    SbvCalcDataFlow(g->liveIn, g->liveGen, g->liveOut, g->liveKill, (char *)changed);
    SbvCalcDataFlow(g->deadIn, g->deadGen, g->deadOut, g->deadKill, (char *)changed);
}

// @ 0x100d59e0 open 18% partial: the original inlines the bit-vector library into this body (SbvCalcDataFlow and its SbvCopy/SbvOr/SbvAnd/SbvCmp helpers); my draft inlines only SbvCalcDataFlow's top level and calls the rest
void __fastcall GdfCalcLiveDead(tagBLOCK *first, tagBLOCK *last)
{
    tagBLOCK *b;
    tagEDGE *e;
    unsigned char changed;

    for (b = last; b != first->prev; b = b->prev) {
        if (b->loop && !(b->loop->flags & 1)) {
            for (e = b->preds; e; e = e->next_pred) {
                tagBLOCK *src = e->src;
                if (b->number <= src->number && src->succs->next_succ) {
                    SbvCopy(GdfUserNonEquivBaseSyms, GB(b)->deadIn);
                    break;
                }
            }
        }
    }
    do {
        changed = 0;
        for (b = last; b != first->prev; b = b->prev)
            GdfUpdateLiveDead(b, &changed);
    } while (changed);
}

