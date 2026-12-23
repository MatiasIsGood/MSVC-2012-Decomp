// @ 0x10113550 open 78%
// RdrOpPushState (reader.obj): an IL push-state node becomes a PUSHSTATE tuple plus its aux
// block, and the reader's tuple stack is popped for it. Shape from the 2005 source
// (c2/reader.c:1794); offsets and helpers from the 2012 listing.
#include "sym.h"

struct tagNODE {
    char pad_0[0x2c];
    int field_2c;
};
struct tagTUPSTACK {
    tagTUPSTACK *next;      // 0x0
    Tuple *head, *tail;     // 0x4, 0x8
    int field_c;            // 0xc
    Tuple *list;            // 0x10
    tagTUPSTACK *prelist;   // 0x14
    tagTUPSTACK *postlist;  // 0x18
};

extern TupleType g_103ea4bc, g_103ea4cc;
extern __declspec(thread) unsigned long tls_108c4;
void *getmem(unsigned pool, unsigned size);
Tuple *RdrTupStackGen(tagTUPSTACK *, Tuple *);
Tuple *RdrTupStackPop(tagTUPSTACK **);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
void RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);

void __fastcall RdrOpPushState(tagTUPSTACK **pstk, tagNODE *n)
{
    tagTUPSTACK *s = *pstk;
    Tuple *ps = Tuple::MakeExcept(0x579, g_103ea4bc);
    Tuple *blk;
    tagTUPSTACK *p;
    Tuple *v;
    Tuple *t;
    Tuple *a;

    ps->field_3c = (int)getmem(0, 0x1c);
    ((int *)ps->field_3c)[2] = n->field_2c;
    blk = Tuple::MakeBlock();
    for (p = s->prelist; p != 0; RdrTupStackPop(&p))
        blk = RdrTupStackGen(p, blk);
    s->prelist = 0;
    t = RdrTupStackGen(s, blk);
    for (p = s->postlist; p != 0; RdrTupStackPop(&p))
        blk = RdrTupStackGen(p, blk);
    s->postlist = 0;
    RdrTupStackPop(&s);
    if (blk->next == 0) {
        *(Tuple **)ps->field_3c = 0;
        Tuple::Free(blk);
    } else {
        *(Tuple **)ps->field_3c = blk;
    }
    if (*(Tuple **)ps->field_3c != 0)
        (*(Tuple **)ps->field_3c)->prev = 0;
    v = RdrTopStackDst(s, 0, g_103ea4cc);
    if (v->operandFlags & 0x40)
        v = Tuple::Copy(v, 0);
    if (v->kind == 6)
        t = Tuple::AppendSrc(ps, v->src);
    else
        t = Tuple::AppendSrc(ps, v);
    ps->src = t;
    ps->type = t->type;
    if ((((unsigned char *)ps->field_3c)[8] & 7) == 2
        && ((t->flags & 0x80)
            || ((((1u << t->kind) & 6) && t->sym->sdsu.definition != 0
                 && ((t->sym->sdsu.definition->flags & 0x80) || (t->sym->sdsu.definition->src->flags & 0x80)))
                || (t->kind == 7 && (t->field_28 | t->field_2c) == 0))))
        ((unsigned char *)ps->field_3c)[0x10] |= 1;
    a = Tuple::MakeTmpReg(ps->src->type);
    ps->dst = a;
    SymSetSyDef(a->sym, ps);
    a->operandFlags |= 0x40;
    Tuple::InsertListAfter(s->tail, ps, 0);
    s->tail = ps;
    if (v->kind == 6) {
        RdrExtract(s, v->type, tls_108c4, 0, 0xff);
        v->src = 0;
        Tuple::Free(v);
    }
    *pstk = s;
}
