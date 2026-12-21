// Liveness computation over blocks.
#include "fleet/color_main.h"

struct LiveBlock;
struct LiveEdge {
    LiveEdge *nextSucc, *nextPred;
    LiveBlock *from, *to;
};
struct LiveBlock {
    char pad[8];
    LiveEdge *pred, *succ;
    char pad_10[0x14];
    unsigned liveIn, liveOut;             // 0x24, 0x28
    unsigned def, use, kill;              // 0x2c..0x34
    unsigned in, out;                     // 0x38, 0x3c
    char pad_40[0x1c];
    unsigned extraUse, extraKill;         // 0x5c, 0x60
};
struct tagCOBLOCKLIST {
    tagCOBLOCKLIST *next, *prev;
    LiveBlock *block;
};

// @ 0x101b80e0 exact
void __fastcall ComputeNewLiveness(tagCOBLOCKLIST *first, tagCOBLOCKLIST *last, int extra)
{
    unsigned changed;
    do {
        changed = 0;
        for (tagCOBLOCKLIST *p = last; p; p = p->prev) {
            LiveBlock *b = p->block;
            unsigned out = 0;
            for (LiveEdge *e = b->succ; e; e = e->nextSucc)
                out |= e->to->in;
            if (out != b->out) {
                unsigned oldIn = b->in;
                unsigned updated = (out & ~b->kill) | b->use;
                b->out = out;
                b->in = updated;
                changed |= updated ^ oldIn;
            }
        }
    } while (changed);

    for (tagCOBLOCKLIST *p = first; p; p = p->next) {
        LiveBlock *b = p->block;
        b->liveIn = b->in;
        b->liveOut = b->out;
        b->in = 0;
        b->out &= b->def;
    }
    do {
        changed = 0;
        for (tagCOBLOCKLIST *p = first; p; p = p->next) {
            LiveBlock *b = p->block;
            unsigned in = 0;
            for (LiveEdge *e = b->pred; e; e = e->nextPred)
                in |= e->from->out;
            in &= b->liveIn;
            if (in != b->in) {
                unsigned oldOut = b->out;
                unsigned updated = ((in & ~b->kill) | b->def) & b->liveOut;
                b->in = in;
                b->out = updated;
                changed |= updated ^ oldOut;
            }
        }
    } while (changed);

    if (extra) {
        for (tagCOBLOCKLIST *p = first; p; p = p->next) {
            LiveBlock *b = p->block;
            b->liveIn = b->in;
            b->in = b->extraUse;
            b->liveOut = b->out;
            b->out = 0;
        }
        do {
            changed = 0;
            for (tagCOBLOCKLIST *p = last; p; p = p->prev) {
                LiveBlock *b = p->block;
                unsigned out = 0;
                for (LiveEdge *e = b->succ; e; e = e->nextSucc)
                    out |= e->to->in;
                if (out != b->out) {
                    unsigned oldIn = b->in;
                    unsigned updated = (out & ~b->extraKill) | b->extraUse;
                    b->out = out;
                    b->in = updated;
                    changed |= updated ^ oldIn;
                }
            }
        } while (changed);
        for (tagCOBLOCKLIST *p = first; p; p = p->next) {
            LiveBlock *b = p->block;
            unsigned oldOut = b->out;
            b->in = 0;
            b->out = 0;
            b->extraUse = oldOut;
        }
    } else {
        for (tagCOBLOCKLIST *p = first; p; p = p->next) {
            LiveBlock *b = p->block;
            unsigned oldIn = b->in;
            b->in = 0;
            b->liveIn = oldIn;
            unsigned oldOut = b->out;
            b->out = 0;
            b->extraUse = 0;
            b->liveOut = oldOut;
        }
    }
}

// @ 0x101b8620 open other: builds gen/kill sets by walking instructions and propagating globalreg masks; source shape not yet found
int __fastcall CreateGenAndKill(tagCOBLOCKLIST *block, tagBV *bv)
{
    (void)block; (void)bv; return 0;
}

// @ 0x101b8990 open other: flags split appearances across a function's blocks with nested bit-vector walks; source shape not yet found
void __fastcall FlagSplitAppears(tagFUNC *func, tagCOBLOCKLIST *block)
{
    (void)func; (void)block;
}
