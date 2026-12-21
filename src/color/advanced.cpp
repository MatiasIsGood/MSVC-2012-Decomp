// The harder parts of the old register allocator: splitting, ordering and spilling.
#include "color.h"

// The sparse bit vector's first word is null exactly when no bit is set.
struct tagBV {
    void *head;                                         // 0x00  0: no bit is set
    unsigned char pool;                                 // 0x04
};

int __fastcall CanRecalc(Tuple *t);

// @ 0x101b9010 exact
tagBV *__fastcall HandleCurrUncolorable(tagSYM *sym, GLOBREGLASS_ENUM cls)
{
    tagBV *pbv = tls_115e0[cls];
    sym->flags |= 2;
    tagBV *result = BvAllocPbv((tagMEMPOOL)9);
    ((unsigned char *)result)[4] = 9;
    SbvSetBit(result, sym->globalRegno);
    InsertAdditionalSplitsOne(sym, pbv);
    if (tls_da20 == 0)
        tls_da20 = sym;
    if (!(sym->flags & 8) && CanRecalc((Tuple *)sym->bv40))
        TryToRecalc(sym);
    return result;
}

// @ 0x101b7520 open 95% regalloc: bv spilled instead of t; extra callee-saved push.
Tuple *__fastcall ColMakeSplitPoint(Tuple *t, tagBV *a, tagBV *b, tagBV *c)
{
    if (a) {
        tagBV *bv = SbvCreateFrom(a);
        for (int pass = 0; pass < 2; pass++) {
            Tuple *p = pass == 0 ? t->dst : t->src;
            do {
                if (p->kind == 1) {
                    tagSYM *s = p->sym;
                    if (s->kind == 2)
                        SbvClrBit(bv, s->globalRegno);
                }
                p = p->next;
            } while (p);
        }
    }
    tagBV *nb = BvAllocPbv((tagMEMPOOL)9);
    ((unsigned char *)nb)[4] = 9;
    if (b) SbvMinus(nb, b);
    if (c) SbvOr(nb, c);
    if (nb->head == 0) {
        SbvFree(nb);
        return 0;
    }
    Tuple *split = Tuple::MakeSplit(nb);
    Tuple::InsertAfter(t, split);
    return split;
}

// A split point that splits one global register number out of `t`: a bit vector for a single symbol (the byte at +4
// is the number of symbols it may hold) with that one bit set, made into a split tuple and inserted after `t`.
// @ 0x101b75d0 exact
Tuple *__fastcall ColMakeSplitPointOne(Tuple *t, unsigned long reg)
{
    tagBV *bv = BvAllocPbv((tagMEMPOOL)9);
    ((unsigned char *)bv)[4] = 9;
    SbvSetBit(bv, reg);
    Tuple *split = Tuple::MakeSplit(bv);
    Tuple::InsertAfter(t, split);
    return split;
}

// @ 0x101b8e80 open other: airlock removal walk not reconstructed.
void __fastcall ForceNoAirlocks(tagSYM *sym)
{
    tagSYM *p = sym->symList;
    while (p != sym->symListEnd) {
        Tuple *t = (Tuple *)p->interf;
        if (t && t->opcode == 0x518 && t->dst && t->dst->sym == sym &&
            (t->dst->flags2 & 0x20000) && p->interf) {
            Tuple *q = *(Tuple **)((char *)p->interf + 4);
            if (q && q->kind == 0x1a)
                ColMakeSplitPointOne(q, sym->globalRegno);
            *(unsigned *)((char *)p->interf + 0x18) |= 0x40000;
            Tuple::Remove(t, 0);
        }
        p = p->nextList;
    }
}

// @ 0x101b9fd0 forced copyprop L8#3 off; copyprop L10#1 off; reg _p ecx
tagSYM *__fastcall InsertByBenefit(tagSYM *list, tagSYM *sym)
{
    int start;
    sym->nextList = 0;
    sym->prevList = 0;
    if (((tagSYM *)sym->def)->kind == 0xd) {
        tagSYM *p = list->nextList;
        tagSYM *prev = list;
        while (p) {
            prev = p;
            p = prev->nextList;
        }
        prev->nextList = sym;
        sym->prevList = prev;
        start = prev->start;
    } else {
        tagSYM *cur = list;
        while (!(cur->flags & 0x40)) {
            if (!cur->nextList)
                break;
            cur = cur->nextList;
        }
        if (!(cur->flags & 0x40)) {
            cur->nextList = sym;
            sym->prevList = cur;
            start = cur->start;
        } else if ((sym->benefit <= cur->benefit || ((tagSYM *)cur->def)->kind == 0xd) && cur == list) {
            sym->nextList = list;
            start = list->start;
            list->prevList = sym;
            list = sym;
        } else {
            while (sym->benefit > cur->benefit && ((tagSYM *)cur->def)->kind != 0xd) {
                if (!cur->nextList)
                    break;
                cur = cur->nextList;
            }
            if (cur->benefit < sym->benefit && ((tagSYM *)cur->def)->kind != 0xd) {
                cur->nextList = sym;
                sym->prevList = cur;
            } else {
                sym->nextList = cur;
                sym->prevList = cur->prevList;
                cur->prevList->nextList = sym;
                cur->prevList = sym;
            }
            start = cur->start;
        }
    }
    sym->start = start;
    return list;
}

// @ 0x101bb490 open other: obvious spill scan not reconstructed.
void __fastcall SpillObvious(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *bv, tagBV *bv2)
{
    tagBV *spilled = 0;
    for (;;) {
        unsigned long reg = SbvNext(bv);
        if (reg == (unsigned long)-1)
            break;
        tagSYM *sym = ColGetGlobreg(reg);
        if (sym->field_28 < 2 && sym->benefit > 0 &&
            sym->bv40 && (*(int *)((char *)sym->bv40 + 8) != 0x518)) {
            ColSpill(func, sym);
            if (!spilled) {
                spilled = BvAllocPbv((tagMEMPOOL)9);
                ((unsigned char *)spilled)[4] = 9;
                SbvSetBit(spilled, reg);
            }
        }
    }
    if (spilled) {
        SbvMinus(bv, spilled);
        if (bv2) SbvMinus(bv2, spilled);
        if (tls_ca1c) SbvMinus(tls_ca1c, spilled);
        SbvFree(spilled);
        tls_ca1c = 0;
        CorrectDeadBits(func, cls);
    }
}

// @ 0x101b8890 open other: hard last-use flagging not reconstructed.
void __fastcall FlagAsNotReallyLastUseHard(tagSYM *sym, Tuple *t)
{
    tagSYM *end = t->dst->sym;
    tagSYM *p = sym->symList;
    int a = SbvTestBit(*(tagBV **)((char *)p + 0x50), sym->globalRegno);
    int b = SbvTestBit(*(tagBV **)((char *)p + 0x4c), sym->globalRegno);
    int c = SbvTestBit(*(tagBV **)((char *)p + 0x4c), end->globalRegno);
    (void)c;
    while (p != sym->symListEnd) {
        if (p->interf && (*(int *)p->interf & 1)) {
            Tuple *q = *(Tuple **)((char *)p->interf + 4);
            if (q && q->kind == 1 && (q->flags2 & 0x4000)) {
                if (q->sym == sym) a = 0;
                if (q->sym == end) b = 1;
                if (a && b) q->flags2 |= 0x200;
            }
        }
        p = p->nextList;
    }
}

// @ 0x101b7fb0 exact
int __fastcall ComponentKilled(tagSYM *sym, Tuple *t, Tuple *from, tagSYM *end)
{
    int alive = 1;
    Tuple *p = from;
    if (t == p)
        return 0;
    tagSYM *cls = (tagSYM *)sym->interf;
    for (p = p->prev; p != t; p = p->prev) {
        if (p->flags & 1) {
            if (alive) {
                for (Tuple *q = p->dst; q; q = q->next) {
                    switch (q->kind) {
                    case 1:
                        if (q->sym == end) {
                            alive = 0;
                            break;
                        }
                        // A register operand for another symbol falls through to the range test.
                    case 2: {
                        tagSYM *other = (tagSYM *)q->field_24;
                        if (cls == (tagSYM *)other->interf) {
                            if (sym == other)
                                return 1;
                            if (sym->field_28 >= other->field_24 + other->field_28)
                                break;
                            if (other->field_28 >= sym->field_24 + sym->field_28)
                                break;
                            return 1;
                        }
                        break;
                    }
                    case 6:
                        if (ItfIsMemberOfPas(cls, (unsigned long)q->sym))
                            return 1;
                        break;
                    case 11:
                        if (ItfPasDirection(p, q) != -1 &&
                            ItfIsMemberOfPas(cls, q->field_24))
                            return 1;
                        break;
                    }
                }
            } else {
                for (Tuple *r = p->src; r; r = r->next)
                    if (r->kind == 1 && r->sym == end)
                        alive = 1;
            }
        } else if (p->kind == 0x19 && p->sym) {
            alive = SbvTestBit(*(tagBV **)((char *)p->sym->def + 0x4c), end->globalRegno);
        }
    }
    return 0;
}
