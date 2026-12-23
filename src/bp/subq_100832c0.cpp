// propagate_freq: block frequency from the probabilities of its incoming forward arcs, relative to loop
// header `head` (bp.obj).
// @ 0x100832c0 open 97% regalloc: ours reuses a zero register (esi/edi) for `b->freq = 0` where the original materializes the immediate and xors esi; the remaining block rotations follow the profile

struct tagBLOCK;

// A flow-graph edge: the arcs of a block's predecessor and successor lists, with the
// branch-prediction counts and probabilities bp keeps on them.
struct GREDGE {
    GREDGE *next_succ;      // 0x00
    GREDGE *next_pred;      // 0x04
    tagBLOCK *src;          // 0x08
    tagBLOCK *dst;          // 0x0c
    char field_10[8];       // 0x10
    __int64 count;          // 0x18
    char field_20[8];       // 0x20
    __int64 prob;           // 0x28
    __int64 backfreq;       // 0x30
};

struct tagBLOCK {
    tagBLOCK *next;         // 0x00
    char field_4[4];        // 0x04
    GREDGE *preds;          // 0x08
    GREDGE *succs;          // 0x0c
    char field_10[0x14];    // 0x10
    unsigned mark;          // 0x24
    char field_28[0x90];    // 0x28
    int number;             // 0xb8
    char field_bc[0x14];    // 0xbc
    __int64 freq;           // 0xd0
};

extern "C" long __cdecl allmul(long, long, long, long);
extern "C" long __cdecl alldiv(long, long, long, long);

void __fastcall propagate_freq(tagBLOCK *b, tagBLOCK *head)
{
    unsigned mark = b->mark;
    GREDGE *e;
    if (mark & 1)
        return;
    if (b == head) {
        b->freq = 100000000;
    } else {
        for (e = b->preds; e; e = e->next_pred) {
            tagBLOCK *src = e->src;
            if (!(src->mark & 1) && src->number < e->dst->number)
                return;                                 // a predecessor is not done yet
        }
        b->freq = 0;
        __int64 back = 0;
        for (e = b->preds; e; e = e->next_pred) {
            if (e->src->number < e->dst->number)
                b->freq += e->count;
            else
                back += e->backfreq;
        }
        if (back > 99999999)
            back = 99999999;
        b->freq = b->freq * 100000000 / (100000000 - back);
    }
    b->mark = mark | 1;
    for (e = b->succs; e; e = e->next_succ) {
        e->count = b->freq * e->prob / 100000000;
        if (e->dst == head)
            e->backfreq = b->freq * e->prob / 100000000;
    }
    for (e = b->succs; e; e = e->next_succ)
        if (e->src->number < e->dst->number)
            propagate_freq(e->dst, head);
}
