// @ 0x101082b0 open 85% frame: the original reserves 0x2c where this build reserves 0x28 (4-byte pad), and the back-edge block creation keeps different registers (sum in ebx/edx vs edi/eax, h->has_count vs the local `all`); the parent-edge pass is otherwise in place.
#include "tuple.h"

struct tagBLOCK;
struct tagARC;
struct tagBV { unsigned *bits; };

struct tagREDGE {
    tagREDGE *next_succ;       // 0x00
    tagREDGE *next_pred;       // 0x04
    tagBLOCK *src;             // 0x08
    tagBLOCK *dst;             // 0x0c
    char field_10[8];
    __int64 count;             // 0x18
    unsigned char count_valid; // 0x20
};
struct tagBLOCK {
    char field_0[4];
    tagBLOCK *prev;            // 0x04
    tagREDGE *preds;           // 0x08
    char field_c[8];
    tagBLOCK *dfoNext;         // 0x14
    char field_18[4];
    Tuple *first;              // 0x1c
    char field_20[0x7c];
    tagBV *dom;                // 0x9c
    char field_a0[0x18];
    int number;                // 0xb8
    unsigned char has_count;   // 0xbc
    char field_bd[0x13];
    __int64 count;             // 0xd0
};
struct tagFGRAPH {
    char field_0[0xc];
    tagBLOCK *dfoFirst;        // 0x0c
};
struct tagFUNC {
    char field_0[8];
    tagFGRAPH *fg;             // 0x08
};

extern unsigned BIT_masks[];
extern unsigned g_100013b4[];
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
tagBLOCK *__fastcall FgInsertBlock(tagFUNC *, tagBLOCK *, Tuple *, Tuple *);
void __fastcall FgRedirectTransfer(tagFUNC *, tagARC *, tagBLOCK *);
void __fastcall FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);

// A loop with several back edges gets a block per extra back edge, so each loop has one latch.
// Returns 1 if the graph changed.
int __fastcall LpCanonicalizeLoops(tagFUNC *f)
{
    int changed = 0;

    for (tagBLOCK *h = f->fg->dfoFirst; h; h = h->dfoNext) {
        tagREDGE *e, *enext;
        int nback = 0;
        tagBLOCK *cur = h;
        tagBLOCK *last = 0;

        if (h->number == -1)
            continue;
        for (e = h->preds; e; e = enext) {
            enext = e->next_pred;
            tagBLOCK *p = e->src;
            if (p->number != -1 && FbvTestBit(p->dom, h->number) && ++nback > 1) {
                Tuple *m;
                tagBLOCK *nb;
                Tuple *oldfirst = cur->first;
                tagREDGE *e2, *ne;
                int all = 1;
                __int64 sum = 0;

                changed = 1;
                m = Tuple::MakeBlock();
                m->line = oldfirst->line;
                Tuple::InsertBefore(oldfirst, m);
                nb = FgInsertBlock(f, cur, m, oldfirst);
                for (e2 = h->preds; e2; e2 = ne) {
                    ne = e2->next_pred;
                    tagBLOCK *q = e2->src;
                    if (q->number != -1 && !FbvTestBit(q->dom, h->number)) {
                        if (e2->count_valid == 0)
                            all = 0;
                        sum += e2->count;
                    }
                }
                nb->has_count = h->has_count ? all : 0;
                nb->count = sum + e->count;
                FgRedirectTransfer(f, (tagARC *)e, nb);
                FgChangeSink((tagARC *)e, nb, f);
                FgAddArc(f, nb, cur);
                cur = nb;
                last = nb;
            }
        }
        if (nback > 1) {
            for (e = h->preds; e; e = enext) {
                enext = e->next_pred;
                tagBLOCK *p = e->src;
                if (p->number != -1 && !FbvTestBit(p->dom, h->number)) {
                    if (cur->prev != p)
                        FgRedirectTransfer(f, (tagARC *)e, last);
                    FgChangeSink((tagARC *)e, cur, f);
                }
            }
        }
    }
    return changed;
}


