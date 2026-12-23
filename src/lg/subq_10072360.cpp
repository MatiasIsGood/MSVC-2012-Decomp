// LgFindLoops (lg.obj): builds the loop tree of a function from its blocks and arcs.
#include "tuple.h"

struct tagBV {
    unsigned __int64 *bits;
};
extern unsigned __int64 BIT_masks[];
extern "C" void *__fastcall getmem(int pool, int size);

struct tagLOOP;
struct tagARC {
    tagARC *nextOutgoing, *nextIncoming; // 0x00, 0x04
    tagBLOCK *source, *sink;             // 0x08, 0x0c
};
struct tagBLOCK {
    tagBLOCK *next, *prev;               // 0x00, 0x04
    tagARC *incoming;                   // 0x08
    char field_c[0xc];
    unsigned flags;                     // 0x18
    Tuple *marker, *end;                 // 0x1c, 0x20
    char field_24[0x88];
    tagLOOP *loop;                      // 0xac
    char field_b0[8];
    int number;                         // 0xb8
    tagBV *dom;                         // 0xbc
};
struct tagLOOP {
    tagLOOP *parent;                    // 0x00
    tagLOOP *child;                     // 0x04
    tagLOOP *next;                      // 0x08
    tagBLOCK *header;                   // 0x0c
    int field_10;
    tagBLOCK *first, *last;              // 0x14, 0x18
    char field_1c[0x30];
    unsigned flags;                     // 0x4c
};
struct tagGRAPH {
    tagBLOCK *first;                    // 0x00
};
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;                    // 0x08
    tagLOOP *loops;                     // 0x0c
    unsigned flags;
    tagBLOCK *entry;
};

void LgMarkLoopBody(tagLOOP *loop, tagBLOCK *block);
void LgMarkNRFLoopBody(tagLOOP *loop, tagBLOCK *first, tagBLOCK *last, tagBLOCK *block);
int LgB1ReachesB2Search(tagBLOCK *first, tagBLOCK *last, tagBLOCK *block);

static __forceinline int LgFindTestBit(int n, tagBV *v)
{
    return (v->bits[(unsigned)n >> 6] & BIT_masks[n & 63]) != 0;
}

// @ 0x10072360 open 65% other: ported from the 2005 source (lg.c:229) with the 2012 block/arc/loop layouts from src/lg/body_walk.cpp; the preheader-splitting block and the tuple/switch scan are left out and the loop flags are guessed
int __fastcall LgFindLoops(tagFUNC *func, int x)
{
    tagLOOP *tailp = (tagLOOP *)getmem(3, 0x50);
    tagBLOCK *b;
    tagARC *e;

    func->loops = tailp;
    for (b = func->graph->first; b; b = b->next)
        b->loop = 0;
    for (b = func->graph->first; b; b = b->next) {
        tagBLOCK *h = b;
        for (e = b->incoming; e; e = e->nextIncoming) {
            tagBLOCK *p = e->source;
            if (h->number < p->number && (h != b || !LgFindTestBit(b->number, p->dom))) {
                for (tagBLOCK *c = func->graph->first; c; c = c->next)
                    c->flags &= ~1;
                if (LgB1ReachesB2Search(b, p, p))
                    h = p;
            }
        }
        tagLOOP *l;
        tagBLOCK *pre;
        if (h != b) {
            // irreducible loop: header b, tail h
            l = (tagLOOP *)getmem(3, 0x50);
            l->flags |= 1;
            l->header = b;
            l->first = b;
            l->last = h;
            pre = b;
        } else {
            // reducible: look for a back edge (b dominates the source)
            tagARC *back = 0;
            for (e = b->incoming; e; e = e->nextIncoming) {
                tagBLOCK *p = e->source;
                if (LgFindTestBit(b->number, p->dom) && b->number <= p->number) {
                    back = e;
                    break;
                }
            }
            if (!back)
                continue;
            if (!x) {
                pre = b->prev;
                if (pre->loop != b->loop)
                    x = 1;
            }
            l = (tagLOOP *)getmem(3, 0x50);
            l->header = b;
            l->last = back->source;
            for (e = b->incoming; e; e = e->nextIncoming)
                if (l->last->number < e->source->number)
                    l->last = e->source;
        }
        if (!b->loop) {
            tailp->next = l;
            tailp = l;
        } else {
            tagLOOP **pp = &b->loop->child;
            while (*pp)
                pp = &(*pp)->next;
            *pp = l;
            l->parent = b->loop;
            if (x)
                pre->loop = b->loop;
        }
        if (((func->flags & 0x20) || (func->graph->first->flags & 0x1000)) &&
            l->header != l->last->next) {
            for (tagBLOCK *c = l->header; c != l->last->next; c = c->next) {
                if (*(int *)((char *)c + 0xa8)) {
                    l->flags |= 4;
                    break;
                }
            }
        }
        if (!(l->flags & 1)) {
            tagBLOCK *p = l->last;
            if (p->loop != l && p != l->header->prev) {
                p->loop = l;
                for (e = p->incoming; e; e = e->nextIncoming)
                    LgMarkLoopBody(l, e->source);
            }
        } else {
            LgMarkNRFLoopBody(l, b, l->last, l->last);
        }
        if (l->flags & 4)
            l->flags |= 1;
        if (l->flags & 1) {
            for (tagLOOP *q = l->parent; q; q = q->parent)
                q->flags |= 1;
        }
    }
    func->loops = func->loops->next;
    return x;
}

