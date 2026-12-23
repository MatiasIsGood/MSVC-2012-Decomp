// Backward liveness over the candidate stores (ssapeepscommon.obj).
#include <malloc.h>
#include "tuple.h"

// @ 0x100dd320 open 32%
struct tagTUPLIST {
    tagTUPLIST *next;       // +0
    Tuple *t;               // +4
};
struct GREDGE {
    GREDGE *next_succ;      // +0
    GREDGE *next_pred;      // +4
    void *src;              // +8
    void *dst;              // +0xc
};
struct BLOCK {
    BLOCK *next;            // +0
    BLOCK *prev;            // +4
    GREDGE *preds;          // +8
    GREDGE *succs;          // +0xc
    char field_10[4];       // +0x10
    unsigned number;        // +0x14
    char field_18[4];       // +0x18
    Tuple *first;           // +0x1c
    Tuple *end;             // +0x20
};
struct FLOWGRAPH {
    BLOCK *first;           // +0
    BLOCK *last;            // +4
};
struct tagFUNC {
    char field_0[8];
    FLOWGRAPH *fg;          // +8
};
extern __declspec(thread) unsigned tls_dc50; // block count
extern __declspec(thread) unsigned tls_114d0; // next PAS index
void *BvAllocPbv(int);
void BvFreeList(void *);
void SbvCopy(void *, void *);
void SbvSetBit(void *, unsigned);
void SbvClrBit(void *, unsigned);
int ItfIsOnlyStackSymPas(Tuple *);
int PpSsaIndir1Covers2(Tuple *, Tuple *);
int ItfPartialInterf(Tuple *, Tuple *);

int __fastcall PpSsaStKillDead(tagFUNC *f, tagTUPLIST *cands)
{
    unsigned n = tls_dc50;
    void **inSet = (void **)_alloca(n * 4);
    void **genSet = (void **)_alloca(n * 4);
    void **outSet = (void **)_alloca(n * 4);
    void *s1;
    void *s2;
    tagTUPLIST *c;
    BLOCK *b;
    unsigned i, k;
    int changed;
    int removed = 0;

    for (i = 0; i < tls_dc50; i++) {
        inSet[i] = BvAllocPbv(8);
        genSet[i] = BvAllocPbv(8);
        outSet[i] = BvAllocPbv(8);
    }
    s1 = BvAllocPbv(8);
    s2 = BvAllocPbv(8);
    k = 0;
    for (c = cands; c != 0; c = c->next) {
        if (!ItfIsOnlyStackSymPas(c->t->dst))
            SbvSetBit(s2, k);
        k++;
    }
    for (b = f->fg->last; b != 0; b = b->prev) {
        Tuple *t;
        unsigned nextPas = tls_114d0;
        BvFreeList(s1);
        for (t = b->end->prev; t != b->first; t = t->prev) {
            Tuple *d, *s;
            if (!(t->flags & 1))
                continue;
            for (d = t->dst; d != 0; d = d->next) {
                if (d->kind == 0x0b && (d->field_e & 7) == 0) {
                    k = 0;
                    for (c = cands; c != 0; c = c->next) {
                        if (PpSsaIndir1Covers2(d, c->t->dst))
                            SbvClrBit(s1, k);
                        k++;
                    }
                }
            }
            for (s = t->src; s != 0; s = s->next) {
                unsigned char sk = s->kind;
                if (sk == 0x0b || sk == 0x0c || sk == 0x0d) {
                    k = 0;
                    for (c = cands; c != 0; c = c->next) {
                        Tuple *cd = c->t->dst;
                        if (ItfPartialInterf(s, cd) ||
                            (s->kind == 0x0b && cd->kind == 0x0b && nextPas <= s->field_14 && nextPas <= cd->field_14))
                            SbvSetBit(s1, k);
                        k++;
                    }
                }
            }
        }
        SbvCopy(s1, genSet[b->number]);
    }
    do {
        changed = 0;
    } while (changed);
    return removed;
}
