// @ 0x1017e4c0 open 85% frame: original aligns ESP to eight (frame align on) and the profile moved the dtor-run blocks to the cold area; the 2005-based reconstruction also differs in the moveEh case set
// PtInlDeleteBlock(tagFUNC *, tagBLOCK *, Tuple **, int) from ptinl.obj, reconstructed
// from the 2005 reference (MSVC-2005-Decomp/c2/ptinl.c) with the 2012 opcode numbers
// read off the listing.
#include "tuple.h"

struct tagFUNC;
struct tagBLOCK {
    tagBLOCK *next;     // +0
    tagBLOCK *prev;     // +4
    char field_8[0x14];
    Tuple *first;       // +0x1c
    Tuple *last;        // +0x20
};
void FgDeleteBlockAndTuples(tagFUNC *, tagBLOCK *);

void __fastcall PtInlDeleteBlock(tagFUNC *f, tagBLOCK *blk, Tuple **pending, int moveEh)
{
    Tuple *end = blk->last;
    Tuple *t = blk->first->next;
    Tuple *stack = *pending;
    tagBLOCK *prev = blk->prev;

    while (t != end) {
        Tuple *next = t->next;
        unsigned op = t->opcode;
        if (op == 0x599) {                  // block start: push
            Tuple::Unlink(t);
            t->next = stack;
            stack = t;
        } else if (op == 0x598) {            // block end: pop, or move before the previous block
            if (stack == 0) {
                Tuple::Unlink(t);
                Tuple::MoveBefore(prev->last, t);
            } else {
                Tuple *s = stack->next;
                Tuple::Free(stack);
                stack = s;
            }
        } else if (moveEh != 0) {
            if (op == 0x57a || op == 0x581 || op == 0x57c || op == 0x5a7 || op == 0x5a8) {
                Tuple::Unlink(t);
                Tuple::MoveBefore(prev->last, t);
            } else if (op == 0x579) {
                if (t->src != 0) {
                    Tuple::ReplaceSrc(t, t->src, Tuple::MakeIntConst(t->src->type, 0));
                    if (t->dst != 0)
                        Tuple::RemoveDst(t, t->dst);
                }
            } else if (op == 0x57b) {        // run of dtor actions: move them, stop at 0x57c
                Tuple *m = t;
                int hitEnd = 0;
                while (m != 0) {
                    Tuple *nx = m->next;
                    if (m == blk->last)
                        hitEnd = 1;
                    if (m->kind != 0x19)
                        Tuple::MoveBefore(prev->last, m);
                    if (m->opcode == 0x57c) {
                        next = nx;
                        break;
                    }
                    m = nx;
                }
                if (m == 0)
                    next = 0;
                if (hitEnd)
                    break;
            }
        }
        t = next;
    }
    *pending = stack;
    FgDeleteBlockAndTuples(f, blk);
}
