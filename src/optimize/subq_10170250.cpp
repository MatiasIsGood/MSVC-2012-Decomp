// OptRotatePeep: (x << c1) | (x >> c2) seen as a rotate (optimize.obj). Follows the 2005 source
// (MSVC-2005-Decomp/c2/optimize.c:4219) with the 2012 names, and the 2012 guards on the thread state
// (Wvm flag at +0x123f4) and InDPStubProcessing.
#include "tuple.h"

struct GoptState2012 {
    char field_0[0x123f4];
    int wvmFlag;                    // 0x123f4
};
extern __declspec(thread) GoptState2012 tls_0;

enum {
    TK_ICONST = 7,
    OPASSIGN = 0x50d,
    OPCONVERT = 0x514,
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPOR = 0x532,
    OPSHL = 0x530,
    OPSHR = 0x537,
    OPINTRINSIC = 0x53a,
};

void __fastcall DetachInstrMemRefRegs(Tuple *t);
Tuple *__fastcall OptRotatePeep(Tuple *t, Tuple *parent, unsigned short intr);
Tuple *__fastcall OptTupMakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                                     void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
int __fastcall OptAreEqualTrees(Tuple *a, Tuple *b);
int __fastcall InDPStubProcessing();
int __fastcall EquivType(TupleType a, TupleType b);

static Tuple *MakeTmpIntrinsic(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                               Tuple *d, unsigned short n)
{
    return Tuple::MakeIntrinsic(op, type, a, b, c, d, 0, 0, n);
}

// @ 0x10170250 open 64% partial: the 2005 rotate decision is there, the 2012 guards and helper set are only partly
void __fastcall DetachInstrMemRefRegs(Tuple *t);
Tuple *__fastcall OptRotatePeep(Tuple *t, Tuple *parent, unsigned short intr)
{
    Tuple *a;
    Tuple *b;
    Tuple *xa;
    Tuple *ca;
    Tuple *cb;
    Tuple *addn = 0;
    Tuple *neg = 0;
    Tuple *v;
    Tuple *r;
    Tuple *t1;
    Tuple *t2;
    unsigned e1, e2;
    int sum = 0;
    TupleType ty;
    unsigned sz;

    if ((t->type.bits & 0xfff) <= 8 && t->opcode == OPOR && tls_0.wvmFlag == 0 && !InDPStubProcessing()) {
        if (intr == 0x9f) {
            e1 = OPSHR;
            e2 = OPSHL;
        } else {
            e1 = OPSHL;
            e2 = OPSHR;
        }
        a = t->src;
        if (a->opcode != e1)
            return t;
        b = a->next;
        if (b == 0 || b->opcode != e2 || b->next != 0)
            return t;
        xa = a->src;
        ca = xa->next;
        if (ca->opcode == OPADD)
            addn = ca;
        else if (ca->opcode == OPCONVERT && ca->src->opcode == OPADD)
            addn = ca->src;
        if (addn == 0 || addn->src->opcode != OPNEG || addn->src->next == 0 ||
            addn->src->next->kind != TK_ICONST || addn->src->next->next != 0) {
            // both shift counts constants
            if (ca->kind != TK_ICONST)
                return t;
            cb = b->src->next;
            if (cb->kind != TK_ICONST)
                return t;
            sum = (int)(int)cb->field_28 + (int)(int)ca->field_28;
            v = xa;
            if ((int)cb->field_28 < (int)ca->field_28) {
                intr = (intr == 0x9f) + 0x9f;
                v = xa;
            }
        } else {
            neg = addn->src;
            sum = (int)(int)neg->next->field_28;
            v = neg->src;
            if (!Tuple::CmpInstrs(v, b->src->next) || OptAreEqualTrees(v, b->src->next) == 0) {
                if (v->opcode == OPCONVERT)
                    v = v->src;
                if (!Tuple::CmpInstrs(v, b->src->next))
                    return t;
                if (OptAreEqualTrees(v, b->src->next) == 0)
                    return t;
            }
        }
        if (sum != 0) {
            ty = xa->type;
            if (ty.BaseType() != 2 || sum != (int)(ty.bits & 0xfff) * 8) {
                if (xa->opcode != OPCONVERT)
                    return t;
                ty = xa->src->type;
                if (ty.BaseType() != 2)
                    return t;
                if ((xa->type.bits & 0xfff) <= (ty.bits & 0xfff))
                    return t;
                if (sum != (int)(ty.bits & 0xfff) * 8)
                    return t;
                if (parent == 0)
                    return t;
                if ((parent->type.bits ^ ty.bits) & 0xfff)
                    return t;
            }
            sz = (ty.bits & 0xfff);
            if (sz == 1)
                intr = (intr == 0x9f) * 2 + 0x5f5;
            else if (sz == 2)
                intr = (intr == 0x9f) * 2 + 0x5f6;
            else if (sz == 8)
                intr = (intr != 0x9f) + 0x32d;
            if (Tuple::CmpInstrs(xa, b->src->src) == 0 && OptAreEqualTrees(xa, b->src->src) != 0) {
                Tuple::UnlinkSrc(a, xa);
                t1 = OptTupMakeTmpUnary(OPASSIGN, xa->type, xa, 0, 0);
                if (!(t1->flags & 1)) {
                    DetachInstrMemRefRegs(t1);
                    t1->operandFlags = (t1->operandFlags & ~0xff) | 2;
                }
                Tuple::UnlinkSrc(a, ca);
                t2 = OptTupMakeTmpUnary(OPASSIGN, ca->type, ca, 0, 0);
                if (!(t2->flags & 1)) {
                    DetachInstrMemRefRegs(t2);
                    t2->operandFlags = (t2->operandFlags & ~0xff) | 2;
                }
                r = MakeTmpIntrinsic(OPINTRINSIC, ty, t1->dst, t2->dst, 0, 0, intr);
                if (!(r->flags & 1)) {
                    DetachInstrMemRefRegs(r);
                    r->operandFlags = (r->operandFlags & ~0xff) | 2;
                }
                r->operandFlags = (r->operandFlags & ~0xff) | 1;
                if (ty.bits != t->type.bits && r->type.bits != t->type.bits)
                    r = OptTupMakeTmpUnary(OPCONVERT, t->type, r, 0, 0);
                if (parent == 0)
                    Tuple::Free(t);
                else
                    Tuple::ReplaceSrc(parent, t, r);
                return r;
            }
        }
    }
    return t;
}



