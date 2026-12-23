// RdrQuestionOp (reader.obj): reads the conditional operator a ? b : c, first half.
#include "tuple.h"

typedef unsigned TY;
struct tagSYM;
struct tagSSR;
struct tagNODE {
    tagSSR *ssr;            // 0x00
};
struct tagSYM2 {
    unsigned ty;            // 0x00
    char field_4[0x18];
    Tuple *def;             // 0x18
    char field_1c[0x28];
    unsigned char kind;     // 0x44
    tagSSR *ssr;            // 0x48
};
struct tagTUPSTACK {
    tagTUPSTACK *next;      // 0x00
    Tuple *head;            // 0x04
    Tuple *tail;            // 0x08
    tagTUPSTACK *pre;       // 0x0c
    tagTUPSTACK *post;      // 0x10
    Tuple *freeList;        // 0x14
    unsigned flags;         // 0x18
};

extern int Wvm_flag;
extern int PogoMasterFlag;
extern int QuestionHasCorsig;
extern int RdrNoQuestion;
extern unsigned char TupCCInverse[];
extern tagTUPSTACK *CurFunc_symtab;

Tuple *__fastcall RdrTupStackPop(tagTUPSTACK **pstk);
void __fastcall RdrTupStackPush(tagTUPSTACK **pstk, Tuple *t);
int __fastcall RdrUnsafeQuestionArm(Tuple *t);
int __fastcall RdrQOpArmShouldBeNull(tagTUPSTACK *s);
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *s);
void __fastcall RdrAppendPostList(tagTUPSTACK *s);
void __fastcall RdrInsertPrelist(tagTUPSTACK *s);
Tuple *__fastcall RdrCmpToSub(tagTUPSTACK **pstk, Tuple *t);
unsigned char __fastcall RdrGetCondCode(tagTUPSTACK **pstk);
void __fastcall RdrAddCvts(Tuple **pt, TY ty, Tuple **where);
void __fastcall RdrUnextract(tagTUPSTACK *s, unsigned char *a, unsigned char *b);
void __fastcall RdrAppendTuple(tagTUPSTACK *s, Tuple *t);
void __fastcall RdrSwapTop2Inl(tagTUPSTACK **pstk);
TY __fastcall type_aryth(TY a, TY b);
int __fastcall MscIsQuestionable(Tuple *dst1, int, TY ty, Tuple *def, Tuple *dst2, unsigned char cc);
Tuple *__fastcall MakeTmpQuestion(unsigned long op, TY ty, Tuple *a, Tuple *b, Tuple *c,
                                 unsigned char cc, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeExcept(unsigned long op, TY ty);
Tuple *__fastcall AppendSrc(Tuple *t, Tuple *a);
Tuple *__fastcall MakeUnary(unsigned long op, TY ty, Tuple *a, Tuple *b,
                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeMbUnary(unsigned long op, TY ty, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeIntConst(TY ty, __int64 value);
Tuple *__fastcall MakeUserVar(int);
Tuple *__fastcall MakeTmpVar(TY ty);
void __fastcall funcnewlabel();
void __fastcall newnametab(int, void *, int, int, int, int, int, int, int);
void __fastcall assert(int);
void __fastcall TupInsertAfter(Tuple *after, Tuple *t);
void __fastcall TupInsertListAfter(Tuple *after, Tuple *t);

// @ 0x10112720 open 39% other: ported the first half of the 2005 source (reader.c:3604) with the 2012 helper names; the 2012 body is 3557 bytes and its relinking/else-arm half is condensed even in the 2005 reference, so the overlap is the arm handling, type unification and cheap-form question tuple
void __fastcall RdrQuestionOp(tagTUPSTACK **pstk, Tuple *t, tagNODE *n, int c)
{
    tagTUPSTACK *cond;
    tagTUPSTACK *arm1;
    tagTUPSTACK *arm2;
    Tuple *dst1 = 0;
    Tuple *dst2 = 0;
    Tuple *res = 0;
    Tuple *cmp;
    Tuple *lblElse;
    Tuple *lblEnd;
    Tuple *detached;
    Tuple *saved;
    Tuple *sub;
    TY ty;
    unsigned char cc = 0;
    int unsafe = 0;
    int isBlk;
    unsigned char a1 = 0, a2 = 0, a3 = 0, a4 = 0;
    int vol;

    cond = *pstk;
    arm1 = cond->next;
    {
        tagTUPSTACK *c0 = cond->next;
        if ((c0->flags & 1) && (c0->flags & 2)) {
            *pstk = c0;
            cond->next = c0->next;
            (*pstk)->next = cond;
            arm1 = *pstk;
        }
    }
    sub = RdrCmpToSub(pstk, t);
    cond = *pstk;                                       // arm 1 (true arm)
    dst1 = RdrQOpArmShouldBeNull(cond) == 0 ? RdrTopStackDst(cond) : 0;
    if (cond->pre != 0 || cond->post != 0 || RdrUnsafeQuestionArm(dst1) || RdrUnsafeQuestionArm(cond->tail))
        unsafe = 1;
    arm2 = cond->next;                                  // arm 2
    dst2 = RdrQOpArmShouldBeNull(arm2) == 0 ? RdrTopStackDst(arm2) : 0;
    if (arm2->pre != 0 || arm2->post != 0 || RdrUnsafeQuestionArm(dst2) || RdrUnsafeQuestionArm(arm2->tail))
        unsafe = 1;
    cond = arm2->next;                                  // the condition
    if ((cond->flags & 1) == 0) {
        cc = RdrGetCondCode(&cond);
        arm2->next = cond;
        RdrNoQuestion = 1;
        cmp = RdrTopStackDst(cond);
        RdrNoQuestion = 0;
        if (cond->post != 0) {
            unsafe = 1;
            RdrAppendPostList(cond);
        }
        detached = 0;
    } else {
        detached = cond->freeList;
        cmp = 0;
        cond->freeList = 0;
        if (cond->post != 0)
            assert(0x1c85);
    }
    // unify the arm types
    if (dst2 == 0) {
        ty = dst1 == 0 ? 0x8000 : dst1->type.bits;
    } else if (dst1 == 0) {
        ty = dst2->type.bits;
    } else if (dst2->type.bits == 0x8000 || dst1->type.bits == 0x8000) {
        ty = 0x8000;
    } else if (dst2->type.bits == dst1->type.bits) {
        ty = dst2->type.bits;
    } else {
        ty = type_aryth(dst2->type.bits, dst1->type.bits);
        RdrAddCvts(&dst1, ty, &(*pstk)->tail);
        RdrSwapTop2Inl(pstk);
        RdrAddCvts(&dst2, ty, &(*pstk)->tail);
        RdrSwapTop2Inl(pstk);
    }
    if (unsafe == 0 && cmp != 0 && ty != 0x8000 &&
        ((Wvm_flag != 0 || RdrNoQuestion == 0) && (Wvm_flag != 0 || PogoMasterFlag == 0)) &&
        (Wvm_flag != 0 || MscIsQuestionable(dst1, 0, ty, (Tuple *)((tagSYM2 *)cmp->sym)->def, dst2, cc))) {
        // the cheap form: one OPQUESTION tuple
        Tuple *x;
        Tuple *at;
        x = RdrTupStackPop(pstk);
        if (x == 0) {
            at = (*pstk)->tail;
            x = RdrTupStackPop(pstk);
        } else {
            at = (*pstk)->tail;
            if ((*pstk)->head->next == at) {
                RdrTupStackPop(pstk);
            } else {
                TupInsertListAfter(at, x);
                x = RdrTupStackPop(pstk);
            }
        }
        if (x != 0)
            TupInsertListAfter((*pstk)->tail, x);
        else
            at = (*pstk)->tail;
        (*pstk)->tail = MakeTmpQuestion(0x53d, ty, dst1, dst2, cmp, TupCCInverse[cc],
                                       TupInsertListAfter, at);
        res = cmp;
    } else {
        // the general form
        isBlk = ((ty >> 12) & 0x1f) == 6 || ((ty >> 12) & 0x1f) == 7;
        vol = (dst2 != 0 && (dst2->flags & 0x40)) || (dst1 != 0 && (dst1->flags & 0x40));
        if (isBlk == 0) {
            if ((ty == 0x6001 || ty == 0x6002 || ty == 0x6004 || ty == 0x6008) && Wvm_flag == 0) {
                newnametab(0, 0, 6, ty & 0xfff, 1, 0, 4, 0, 0);
                res = MakeUserVar(0);
            } else if (ty == 0x8000) {
                res = 0;
            } else {
                res = MakeTmpVar(ty);
            }
        }
    }
    // arm 1
    if (dst1 != 0) {
        if (isBlk) {
            RdrTupStackPush(pstk, dst1);
            RdrUnextract(*pstk, &a1, &a2);
            dst1 = RdrTupStackPop(pstk);
        }
        if (res == 0) {
            Tuple *e = MakeExcept(0x1c3, 0x8000);
            AppendSrc(e, dst1);
            RdrAppendTuple(*pstk, e);
        } else if (((res->type.bits >> 12) & 0x1f) == 6 || ((res->type.bits >> 12) & 0x1f) == 7) {
            (*pstk)->tail = MakeMbUnary(0x1bb, res->type.bits, res, dst1, MakeIntConst(0, 0),
                                       TupInsertListAfter, (*pstk)->tail);
        } else {
            (*pstk)->tail = MakeUnary(0x1b9, res->type.bits, res, dst1, TupInsertListAfter, (*pstk)->tail);
        }
    }
    if ((*pstk)->pre != 0)
        RdrInsertPrelist(*pstk);
    if ((*pstk)->post != 0)
        RdrAppendPostList(*pstk);
    funcnewlabel();
    lblElse = 0;
    lblEnd = 0;
    RdrAppendTuple(*pstk, lblEnd);
    saved = RdrTupStackPop(pstk);
    // arm 2
    if (dst2 != 0) {
        if (isBlk) {
            RdrTupStackPush(pstk, dst2);
            RdrUnextract(*pstk, &a3, &a4);
            dst2 = RdrTupStackPop(pstk);
        }
        if (res == 0) {
            Tuple *e = MakeExcept(0x1c3, 0x8000);
            AppendSrc(e, dst2);
            RdrAppendTuple(*pstk, e);
        } else if (((res->type.bits >> 12) & 0x1f) == 6 || ((res->type.bits >> 12) & 0x1f) == 7) {
            (*pstk)->tail = MakeMbUnary(0x1bb, res->type.bits, res, dst2, MakeIntConst(0, 0),
                                       TupInsertListAfter, (*pstk)->tail);
        } else {
            (*pstk)->tail = MakeUnary(0x1b9, res->type.bits, res, dst2, TupInsertListAfter, (*pstk)->tail);
        }
    }
    if ((*pstk)->pre != 0)
        RdrInsertPrelist(*pstk);
    if ((*pstk)->post != 0)
        RdrAppendPostList(*pstk);
    (*pstk)->tail = MakeUnary(0x1e0, 0, lblEnd, 0, TupInsertListAfter, (*pstk)->tail);
    RdrTopStackDst(0);
    if (sub != 0) {
        tagTUPSTACK *p;
        Tuple *tgt = RdrTopStackDst(*pstk);
        if (tgt == 0 || tgt->kind != 2 || ((tagSYM2 *)tgt->sym)->def == 0)
            assert(0x1dac);
        for (p = *pstk;; p = p->next) {
            if (p == 0)
                assert(0x1dbb);
            if (p->pre != 0 && p->pre->head->next == ((tagSYM2 *)tgt->sym)->def) {
                p = p->pre;
                break;
            }
            if (p->head->next == ((tagSYM2 *)tgt->sym)->def)
                break;
        }
        sub->next = ((tagSYM2 *)tgt->sym)->def;
        sub->prev = ((tagSYM2 *)tgt->sym)->def->prev;
        ((tagSYM2 *)tgt->sym)->def->prev = sub;
        p->head->next = sub;
    }
    (void)lblElse;
    (void)detached;
    (void)vol;
}



