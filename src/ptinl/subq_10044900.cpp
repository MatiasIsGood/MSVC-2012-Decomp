// Duplicating an inlinee block: the duplicate is wrapped in inline markers and
// spliced in front of the original (ptinl.obj).
#include "tuple.h"

struct tagARC {
    tagARC *nextOut;                // 0x00
    tagARC *nextIn;                 // 0x04
    struct tagBLOCK *source;        // 0x08
    struct tagBLOCK *destination;   // 0x0c
};
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    void *preds;                    // 0x08
    tagARC *succs;                  // 0x0c
    char field_10[8];
    unsigned flags;                 // 0x18
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
    char field_24[0x9c];
    int field_c0;                   // 0xc0
};
struct tagFUNC {
    void *symbol;                   // 0x00
    void *field_4;                  // 0x04
    void *graph;                    // 0x08
};

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);
#define THREAD_BASE ((char *)((void **)__readfsdword(0x2c))[tls_index])
#define FROM_INLINING (*(int *)(THREAD_BASE + 8 + 0xdd28))

Tuple *__fastcall MakeBlock();
void __fastcall InsertAfter(Tuple *where, Tuple *t);
tagBLOCK *__fastcall FgInsertBlock(tagFUNC *func, tagBLOCK *block, Tuple *start, Tuple *end);
Tuple *__fastcall CopyUniqueList(Tuple *t, int flag);
Tuple *__fastcall MakePragma(int opcode);
void __fastcall InsertListAfter(Tuple *where, Tuple *list, int flag);
Tuple *__fastcall GetListTail(Tuple *t);
void __fastcall InsertBefore(Tuple *where, Tuple *t);
void __fastcall PtInlDeleteBlockStartEnd(tagBLOCK *block);
void __fastcall Remove(Tuple *t);
void __fastcall FgAddArc(tagFUNC *func, tagBLOCK *from, tagBLOCK *to);

// @ 0x10044900 open 94% layout: whole body present; the profiled original orders the splice path out of line and homes blk/dup in the opposite registers, and its frame has one unused padding slot
void __fastcall PtInlDupInlineeBlock(tagFUNC *f, tagBLOCK *blk)
{
    Tuple *nb;
    Tuple *last;
    Tuple *start;
    Tuple *copy = 0;
    tagBLOCK *dup;

    nb = MakeBlock();
    InsertAfter(blk->first->prev, nb);
    dup = FgInsertBlock(f, blk, nb, blk->first);

    last = blk->last->prev;
    last->next = 0;
    start = blk->first->next;
    if (start->kind == 0x1a)
        start = start->next;
    if (start != 0) {
        Tuple *m1;
        Tuple *m2;
        Tuple *p;
        Tuple *prevP = 0;
        Tuple *tail;
        Tuple *ins;
        Tuple *x;

        copy = CopyUniqueList(start, 0);
        m1 = MakePragma(0x5a7);
        for (p = copy; p != 0 && p->kind == 0x16; p = p->next)
            prevP = p;
        if (prevP == 0) {
            m1->next = copy;
            copy->prev = m1;
            copy = m1;
        } else {
            InsertListAfter(prevP, m1, 0);
        }
        m2 = MakePragma(0x5a8);
        tail = GetListTail(copy);
        ins = 0;
        for (x = tail; x != 0 && (x->kind == 0x16 || x->kind == 0x11); x = x->prev) {
            ins = x;
            if (x == m1)
                break;
        }
        if (ins == m1)
            InsertListAfter(ins, m2, 0);
        else if (ins == 0)
            InsertListAfter(tail, m2, 0);
        else
            InsertBefore(ins, m2);
        InsertListAfter(dup->first, copy, 0);
    }
    blk->last->prev->next = blk->last;
    dup->flags |= 2;
    blk->flags &= ~2;
    if (FROM_INLINING == 0) {
        PtInlDeleteBlockStartEnd(blk);
        Tuple *end = blk->last;
        Tuple *t = blk->first->next;
        while (t != end) {
            Tuple *next = t->next;
            if (t->opcode == 0x57a) {
                Remove(t);
            } else if (t->opcode == 0x57b) {
                Tuple *m = t;
                do {
                    t = m->next;
                    Remove(m);
                    if (t == 0)
                        break;
                    m = t;
                } while (t->opcode != 0x57c);
                next = t->next;
                Remove(t);
            }
            t = next;
        }
    } else {
        PtInlDeleteBlockStartEnd(dup);
    }
    for (tagARC *arc = blk->succs; arc != 0; arc = arc->nextOut)
        FgAddArc(f, dup, arc->destination);
}

