// Region propagation over the flow graph (rgn.obj).
#include "tuple.h"

// @ 0x10103950 open 58% regalloc: switch case opcode mapping guessed (jump table not readable), frame 8 vs 0x10, block order differs
struct tagREGION;
struct BLOCK;
struct GREDGE {
    GREDGE *next_succ;      // +0
    GREDGE *next_pred;      // +4
    BLOCK *src;             // +8
    BLOCK *dst;             // +0xc
};
struct BLOCK {
    BLOCK *next;            // +0
    BLOCK *prev;            // +4
    GREDGE *preds;          // +8
    GREDGE *succs;          // +0xc
    char field_10[0xc];     // +0x10
    Tuple *first;           // +0x1c
    Tuple *end;             // +0x20
    tagREGION *ent;         // +0x24
    tagREGION *xfer;        // +0x28
    tagREGION *exit;        // +0x2c
};
struct FLOWGRAPH {
    BLOCK *first;           // +0
    BLOCK *last;            // +4
};
struct tagFUNC {
    char field_0[8];
    FLOWGRAPH *fg;          // +8
    char field_c[0x20];
    tagREGION *regionTree;  // +0x2c
};
struct tagREGION {
    int field_0;
    int kind;
    Tuple *start;
    struct tagREGIONLIST *children;
    tagREGION *parent;      // +0x10
    char field_14[0xc];
    union { tagREGION *catchParent; void *finallyInfo; };
    int field_24;
    int field_28, field_2c, field_30;
};
extern __declspec(thread) int tls_123f4;
int __fastcall RgnIs1DominatedBy2(tagREGION *, tagREGION *);

static tagREGION *RgnMeet(tagREGION *a, tagREGION *b)
{
    if (a == 0)
        return b;
    if (b == 0)
        return a;
    tagREGION *p = a;
    while (p != b) {
        p = p->parent;
        if (p == b)
            return b;
        if (p == 0)
            return a;
    }
    return b;
}

static tagREGION *RgnCommonAncestor(tagREGION *a, tagREGION *b)
{
    if (b == 0)
        return a;
    for (tagREGION *x = a;; x = x->parent)
        for (tagREGION *y = b; y != 0; y = y->parent)
            if (y == x)
                return x;
}

void __fastcall RgnPropagateRegionsThruFlowGraph(tagFUNC *f)
{
    BLOCK *b;
    Tuple *t;
    tagREGION *r;
    int changed;

    for (b = f->fg->first; b != 0; b = b->next) {
        b->ent = 0;
        b->xfer = 0;
        b->exit = 0;
        for (t = b->first->next; t != b->end; t = t->next) {
            r = (tagREGION *)t->block;
            switch (t->opcode) {
            case 0x56f: case 0x571: case 0x573: case 0x575:
                b->xfer = r;
                b->exit = r ? r->parent : 0;
                break;
            case 0x577:
                b->xfer = r;
                b->exit = r->field_28 ? ((tagREGION *)r->field_28)->parent : 0;
                break;
            case 0x579: case 0x57b:
                if (r != 0)
                    b->xfer = r;
                b->exit = f->regionTree;
                break;
            case 0x57d: case 0x57f:
                if (r != 0)
                    b->xfer = r;
                break;
            case 0x581: case 0x583:
                if (b->xfer == 0)
                    b->xfer = r;
                b->ent = r ? r->parent : 0;
                break;
            case 0x585: case 0x587: case 0x589: case 0x58b:
                if (b->xfer == 0)
                    b->xfer = r;
                b->ent = r->parent;
                break;
            case 0x58d:
                b->xfer = f->regionTree;
                break;
            case 0x590: {
                tagREGION *x = (tagREGION *)t->field_28;
                b->xfer = x;
                b->ent = x->parent;
                break;
            }
            }
        }
    }
    f->fg->first->ent = f->regionTree;
    do {
        changed = 0;
        for (b = f->fg->last; b != 0; b = b->prev) {
            tagREGION *xfer = b->xfer;
            tagREGION *ent = b->ent;
            tagREGION *ext = b->exit;
            if (xfer != 0) {
                if (ent == 0)
                    b->ent = xfer;
                if (ext == 0)
                    b->exit = xfer;
            } else {
                tagREGION *fromSucc = ext;
                tagREGION *fromPred = ent;
                GREDGE *e;
                for (e = b->succs; e != 0; e = e->next_succ)
                    fromSucc = RgnMeet(fromSucc, e->dst->ent);
                for (e = b->preds; e != 0; e = e->next_pred)
                    fromPred = RgnMeet(fromPred, e->src->exit);
                tagREGION *a = fromPred;
                if (a == 0)
                    a = fromSucc;
                if (a != 0) {
                    tagREGION *s = fromSucc;
                    if (s != 0 && s != a) {
                        tagREGION *x = RgnCommonAncestor(a, s);
                        changed = 1;
                        b->ent = x;
                        b->exit = x;
                    } else {
                        s = a;
                        if (a != ext || a != ent) {
                            tagREGION *x = RgnCommonAncestor(a, s);
                            changed = 1;
                            b->ent = x;
                            b->exit = x;
                        }
                    }
                }
            }
        }
    } while (changed);
    for (b = f->fg->last; b != 0; b = b->prev) {
        tagREGION *r = b->xfer;
        if (r == 0)
            r = b->ent;
        if (r == 0)
            r = f->regionTree;
        for (t = b->first->next; t != b->end; t = t->next)
            if ((1u << t->kind) & 0xaffff000u)
                t->block = (tagBLOCK *)r;
    }
}
