// SsaPrunePhis (ssa_core.obj): drop the phis and rhos the SSA construction left unreached.
#include "ssa.h"

struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    char field_4[0x18];         // 0x04
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
};

struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;          // 0x08
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;         // 0x08
    char field_9[0x17];
    int number;                 // 0x20
};

// A pair recorded while walking a copy chain: the tuple to fix and the use that led to it.
struct SymList {
    SymList *next;              // 0x00
    Tuple *first;               // 0x04
    Tuple *second;              // 0x08
};

extern "C" SymList *__fastcall MscListNew(unsigned pool, SymList **head);
extern "C" void __fastcall freemem(unsigned pool);
extern "C" void __fastcall Remove(Tuple *t);
extern int RegAttrib[];

void __fastcall SsaClearPhiVisited(tagFUNC *func);
void __fastcall SsaRemoveAllUses(Tuple *t);

#define ISPHI(t) ((t)->opcode == 0x529 || (t)->opcode == 0x52a)

// @ 0x1007b2e0 open 73% regalloc: the original keeps func/work/t in [ebp-0x10]/[ebp-4]/[ebp-0xc] (frame 0x14) and walks the seed list in esi; ours allocates differently (frame 0xc), and the opcode condition chain is reconstructed from the 2005 source, not exact
void __fastcall SsaPrunePhis(tagFUNC *func)
{
    Tuple *t;
    SymList *work = 0;
    SymList *recycled = 0;
    tagBLOCK *b;
    int changed;

    SsaClearPhiVisited(func);
    t = (*func->blocks)->first;
    if (t != 0) {
        // seed: phis and rhos reached from the operands of real instructions
        do {
            unsigned op = t->opcode;
            if ((t->flags & 1) &&
                !(t->kind == 0x14 && op == 0x555) &&
                op != 0x547 && op != 0x54e && op != 0x54d && op != 0x54c &&
                (op == 0x577 || op == 0x574 || op == 0x58f || op == 0x583 || op == 0x571 ||
                 op == 0x56f || op == 0x573 || t->kind != 0x15) &&
                op != 0x529 && op != 0x52a) {
                Tuple *s;
                for (s = t->src; s; s = s->next) {
                    int mask = (1 << s->kind) & 6;
                    if (!mask)
                        continue;
                    if (s->kind == 1 && s->field_28 != 0 &&
                        *(unsigned char *)(s->field_28 + 8) == 1 &&
                        (RegAttrib[*(int *)(s->field_28 + 0x20)] & 4))
                        continue;
                    if ((s->field_14 & 3) != 0 || s->prev == 0 || (s->prev->field_14 & 3) != 2)
                        continue;
                    Tuple *d = s->prev->prev;
                    if (d == 0 || !ISPHI(d) || d->field_24 != 0)
                        continue;
                    d->field_24 = 1;
                    SymList *node = MscListNew(0x19, &recycled);
                    node->next = work;
                    node->first = d;
                    work = node;
                }
                unsigned w = t->field_14;
                if ((w & 3) == 0 && w != 0 && (((Tuple *)w)->field_14 & 3) == 2) {
                    Tuple *d = ((Tuple *)w)->prev;
                    if (d->field_24 == 0) {
                        d->field_24 = 1;
                        SymList *node = MscListNew(0x19, &recycled);
                        node->next = work;
                        node->first = d;
                        work = node;
                    }
                }
            }
            t = t->next;
        } while (t != 0);

        // propagate: a reached phi reaches the phis and rhos behind its own operands
        while (work != 0) {
            SymList *n = work;
            work = n->next;
            n->next = recycled;
            recycled = n;
            for (Tuple *s = n->first->src; s; s = s->next) {
                Tuple *def = s->prev;
                if (def == 0 || (def->field_14 & 3) != 2)
                    continue;
                Tuple *d = def->prev;
                if (!ISPHI(d) || d->field_24 != 0)
                    continue;
                d->field_24 = 1;
                SymList *node = MscListNew(0x19, &recycled);
                node->next = work;
                node->first = d;
                work = node;
            }
        }
    }

    // unreached phis (at the top of a block) and rhos (at the bottom) lose their uses ...
    changed = 0;
    for (b = *func->blocks; b; b = b->next) {
        Tuple *e = b->last;
        Tuple *p;
        for (t = b->first->next; t != e;) {
            Tuple *nx = t->next;
            if (t->opcode == 0x529) {
                if (t->field_24 == 0) {
                    SsaRemoveAllUses(t);
                    changed = 1;
                }
                t = nx;
            } else if (t->kind == 0x1a) {
                t = nx;
            } else {
                break;
            }
        }
        for (p = e->prev; p != b->first;) {
            Tuple *pv = p->prev;
            if (p->opcode == 0x52a && p->field_24 == 0) {
                SsaRemoveAllUses(p);
                changed = 1;
            }
            p = pv;
        }
    }
    // ... and then are unlinked
    if (changed) {
        for (b = *func->blocks; b; b = b->next) {
            Tuple *e = b->last;
            Tuple *p;
            for (t = b->first->next; t != e;) {
                Tuple *nx = t->next;
                if (t->opcode == 0x529) {
                    if (t->field_24 == 0)
                        Remove(t);
                    t = nx;
                } else if (t->kind == 0x1a) {
                    t = nx;
                } else {
                    break;
                }
            }
            for (p = e->prev; p != b->first;) {
                Tuple *pv = p->prev;
                if (p->opcode == 0x52a && p->field_24 == 0)
                    Remove(p);
                p = pv;
            }
        }
    }
    freemem(0x19);
}


