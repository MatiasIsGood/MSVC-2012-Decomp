// build: /O2
// @ 0x10127d70 open 86% regalloc: flags spills to a frame, TLS base hoisted, and 9 is built with mov instead of lea
//
// GdfInitFlowGraphNode: clear the shared-in/shared-out flags of a flow-graph
// node and give every block its dataflow bit vectors. flags bit 0 allocates the
// live/dead sets (0x24..0x40); bit 2 allocates the available-expression sets
// (0x44..0x68). A block with a single predecessor that is its lexical
// predecessor and has no other successor shares that predecessor's out sets as
// its own in sets (node flags 0x100000 / 0x200000).

struct tagBV {
    tagBV *next;                 // +0, free-list link
    signed char pool;            // +4
};

struct GdfEdge {
    GdfEdge *next;               // +0
    GdfEdge *nextPred;           // +4
    struct GdfNode *src;         // +8
};

struct GdfNode {
    GdfNode *next;               // +0
    void *field_4;               // +4
    GdfEdge *preds;              // +8
    GdfEdge *succs;              // +0xc
    void *field_10;              // +0x10
    void *field_14;              // +0x14
    unsigned flags;              // +0x18
    void *field_1c;              // +0x1c
    void *field_20;              // +0x20
};

struct tagBLOCK {
    GdfNode n;                   // +0
    tagBV *liveGen;              // +0x24
    tagBV *liveKill;             // +0x28
    tagBV *liveIn;               // +0x2c
    tagBV *liveOut;              // +0x30
    tagBV *deadGen;              // +0x34
    tagBV *deadKill;             // +0x38
    tagBV *deadIn;               // +0x3c
    tagBV *deadOut;              // +0x40
    tagBV *availGen;             // +0x44
    tagBV *availKill;            // +0x48
    tagBV *availAltered;         // +0x4c
    tagBV *availIn;              // +0x50
    tagBV *availOut;             // +0x54
    tagBV *field_58;             // +0x58
    tagBV *loopAvailIn;          // +0x5c
    tagBV *loopAvailOut;         // +0x60
    tagBV *field_64;             // +0x64
    tagBV *field_68;             // +0x68
};

void *__fastcall getmem(unsigned);

extern __declspec(thread) unsigned char tls_0[0xdf00];
#define FREELIST(i) (*(tagBV **)(tls_0 + 0x5c8 + (i) * 4))

// The inline body of the bit-vector allocator: take a node from the pool's
// free list or make one, then stamp its pool id.
static __forceinline tagBV *SbvCreateInl(int pool)
{
    tagBV *bv = FREELIST(pool);
    if (bv == 0) {
        bv = (tagBV *)getmem(9);
    } else {
        FREELIST(pool) = bv->next;
        bv->next = 0;
    }
    bv->pool = (signed char)pool;
    return bv;
}

#define GDF_SOLE_FALLTHRU_PRED(b, p)                                                       \
    ((b)->n.preds && !(b)->n.preds->nextPred && ((p) = (tagBLOCK *)(b)->n.preds->src) &&    \
     (p)->n.succs && !(p)->n.succs->next && (p)->n.next == &(b)->n)

void __fastcall GdfInitFlowGraphNode(tagBLOCK *b, int flags)
{
    b->n.flags &= 0xffcfffff;
    if (flags & 1) {
        tagBLOCK *p;
        if (!GDF_SOLE_FALLTHRU_PRED(b, p)) {
            b->liveIn = SbvCreateInl(9);
            b->deadIn = SbvCreateInl(9);
        } else {
            b->n.flags |= 0x100000;
            p->n.flags |= 0x200000;
            b->liveIn = p->liveOut;
            b->deadIn = p->deadOut;
        }
        b->liveGen = SbvCreateInl(9);
        b->liveKill = SbvCreateInl(9);
        b->liveOut = SbvCreateInl(9);
        b->deadGen = SbvCreateInl(9);
        b->deadKill = SbvCreateInl(9);
        b->deadOut = SbvCreateInl(9);
    } else {
        b->liveGen = 0;
        b->liveKill = 0;
        b->liveIn = 0;
        b->liveOut = 0;
        b->deadGen = 0;
        b->deadKill = 0;
        b->deadIn = 0;
        b->deadOut = 0;
    }
    if (flags & 4) {
        tagBLOCK *p;
        if (!GDF_SOLE_FALLTHRU_PRED(b, p)) {
            b->availIn = SbvCreateInl(9);
            b->loopAvailIn = SbvCreateInl(9);
            b->field_64 = SbvCreateInl(9);
        } else {
            b->n.flags |= 0x100000;
            p->n.flags |= 0x200000;
            b->availIn = p->availOut;
            b->loopAvailIn = p->loopAvailOut;
            b->field_64 = p->field_68;
        }
        b->availGen = SbvCreateInl(9);
        b->availKill = SbvCreateInl(9);
        b->availAltered = SbvCreateInl(9);
        b->availOut = SbvCreateInl(9);
        b->field_58 = 0;
        b->loopAvailOut = SbvCreateInl(9);
        b->field_68 = SbvCreateInl(9);
    } else {
        b->availGen = 0;
        b->availKill = 0;
        b->availAltered = 0;
        b->availIn = 0;
        b->availOut = 0;
        b->field_58 = 0;
        b->loopAvailIn = 0;
        b->loopAvailOut = 0;
        b->field_68 = 0;
    }
}
