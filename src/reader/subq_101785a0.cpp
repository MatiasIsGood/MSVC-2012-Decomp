// Finishing an expression in the reader's tuple stack: merge a pending list and
// fold a trailing "tmp = *p" load of a block just assigned.
// build: /GS
#include "tuple.h"

struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
    int flags;
    Tuple *list;
    tagTUPSTACK *pre, *post;
};
struct tagSYM {
    int ty;
    int kind;
    tagSYM *base;
    tagSYM *equivNext;
    Tuple *def;
};

Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
void RdrInsertPrelist(tagTUPSTACK *);
Tuple *GetListTail(Tuple *);

// @ 0x101785a0 open 48% partial: draft from the 2005 source; the 2012 float/exception path (newname/SymMakeUserVar/MakeDataAddr/MakeExcept) and the stack merges are not reconstructed
void __fastcall RdrEndOfExpr(tagTUPSTACK *s)
{
    if (s->flags & 1) {
        Tuple *hold = s->list;
        Tuple *nxt = s->tail->next;
        s->tail->next = hold;
        hold->prev = s->tail;
        if (nxt)
            Tuple::InsertListAfter(hold, nxt);
        s->flags &= ~1;
        s->tail = GetListTail(s->tail);
        s->list = 0;
    }
    Tuple *last = s->tail;
    Tuple *t = last->prev;
    if ((last->flags & 1) && last->sym->kind == 5 && t != 0 && t->opcode == 0x50e
        && t->dst->kind == 2 && t->dst->sym->base == last->sym) {
        Tuple *a = t->prev;
        if (a->opcode == 0x510 && ((1 << a->src->kind) & 0x1e) != 0 && a->dst->sym == last->sym) {
            Tuple *cp = Tuple::Copy(a->src, 0);
            a->prev->next = 0;
            Tuple::InsertListAfter(a->prev, cp, 0);
            s->tail = cp;
            TupleType ty;
            ty.bits = t->type.bits & 0xfff;
            Tuple *ex = RdrExtract(s, ty, 0, 0, t->dst->condition);
            Tuple::ReplaceDst(t, t->dst, Tuple::Copy(ex, 0));
            Tuple::Free(a);
            Tuple::Free(t->next);
            t->next = 0;
            Tuple::InsertListAfter(ex->prev, t, 0);
            t->next = 0;
            s->tail = t;
            Tuple::Free(ex);
        }
    }
    tagTUPSTACK *p = s->pre;
    if (p != 0) {
        tagTUPSTACK *lastPre = p;
        while (lastPre->next != 0)
            lastPre = lastPre->next;
        Tuple *v = s->tail;
        if (s->head->next == v && ((1 << v->kind) & 0xffe) != 0
            && (v->kind == 1 || (v->kind == 2 && v->src->kind == 1))) {
            tagSYM *sym = v->kind == 1 ? v->sym : v->src->sym;
            if (sym != 0 && sym->kind == 5 && sym->def == 0) {
                Tuple *ins = lastPre->tail;
                if (ins->flags & 1)
                    ins = ins->prev;
                if ((ins->kind == 0x19 || ins->kind == 0x18) && ins->dst != 0 && ins->dst->sym == sym) {
                    Tuple::RemoveDst(ins, ins->dst);
                    if (ins != lastPre->tail) {
                        Tuple::Unlink(lastPre->tail);
                        Tuple::Free(lastPre->tail);
                        lastPre->tail = ins;
                    }
                    Tuple::Unlink(s->tail);
                    Tuple::Free(s->tail);
                    s->tail = s->head;
                    RdrInsertPrelist(s);
                }
            }
        }
    }
}
