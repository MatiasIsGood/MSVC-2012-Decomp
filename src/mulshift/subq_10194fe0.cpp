// MsUnsignedDivide (mulshift.obj): unsigned divide by a constant, as a magic-number multiply and shift.
#include "tuple.h"

struct umag {
    unsigned multiplier;    // 0x00
    int add;                // 0x04
    int shift;              // 0x08
};
struct umag64 {
    int m;                  // 0x00
    int mhi;                // 0x04
    int s;                  // 0x08
    int field_c;            // 0x0c
};

extern umag *__fastcall MsGetUnsignedMagic(unsigned long d);
extern umag64 *__fastcall MsGetUnsignedMagic64(int lo, int hi);
extern TupleType g_103e81bc;
extern TupleType g_103e81cc;
extern Tuple *__fastcall MsCreateMulHi(TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *where);
extern void __fastcall MsGenMulShift(Tuple *t);
extern int __fastcall CanEnreg(TupleType *type);
extern Tuple *__fastcall SymMakeTmpVar(TupleType *type);
extern Tuple *__fastcall MakeReg(unsigned long op, TupleType type, Tuple *extra);
extern int __fastcall EquivType(TupleType *a, TupleType *b);
extern Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                   void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
extern Tuple *__fastcall MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
extern Tuple *__fastcall MakeTmpUnary(unsigned long op, TupleType type, Tuple *a,
                                      void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
extern Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
extern void __fastcall Volatilize(Tuple *t, int flag);
extern void __fastcall SymSetSyDef(Tuple *sym);
extern Tuple *__fastcall Copy(Tuple *t, int pool);
extern Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int a);
extern int __fastcall MdmPutShorteningConverts(Tuple *t);
extern void __fastcall Remove(Tuple *t);

// @ 0x10194fe0 open 51% other: ported from the 2005 source (mulshift.c:804); the 2012 version reworks the register/convert handling (CanEnreg, Volatilize, SymSetSyDef, shortening converts) and is profile-split, so only the magic/mulhi/shift skeleton overlaps
void __fastcall MsUnsignedDivide(Tuple *t)
{
    TupleType ty;
    unsigned short size = t->type.bits & 0xfff;
    Tuple *x = t->src;
    Tuple *c = x->next;
    umag *mg;
    int sh;
    Tuple *tmp;
    Tuple *q;
    Tuple *hi;
    Tuple *dstLeaf;

    if (size <= 4) {
        mg = MsGetUnsignedMagic(c->field_28);
        ty.bits = g_103e81bc.bits;
    } else {
        mg = (umag *)MsGetUnsignedMagic64(c->field_28, c->field_2c);
        ty.bits = g_103e81cc.bits;
    }
    sh = mg->shift;
    if (mg->add == 0) {
        if (!EquivType((TupleType *)((char *)x + 0x10), &ty))
            x = MakeTmpUnary(0x510, ty, x, Tuple::InsertBefore, t)->dst;
        c = MakeIntConst(ty, mg->multiplier);
        dstLeaf = SymMakeTmpVar(&ty);
        Tuple *reg = MakeReg(0x4fb, ty, dstLeaf);
        hi = MsCreateMulHi(ty, reg, x, c, t);
        q = hi->dst;
    } else {
        tmp = MakeTmpUnary(0x52e, ty, x, Tuple::InsertBefore, t);
        if (*(unsigned *)((char *)x + 0x1c) & 0x40)
            Volatilize(tmp, 0);
        Tuple *x2 = tmp->dst;
        dstLeaf = SymMakeTmpVar(&ty);
        Tuple *reg = MakeReg(0x4fb, ty, dstLeaf);
        c = MakeIntConst(ty, mg->multiplier);
        hi = MsCreateMulHi(ty, reg, x2, c, t);
        Tuple *h = hi->dst;
        q = MakeTmpBinary(0x52c, ty, x2, h, Tuple::InsertBefore, t)->dst;
        c = MakeIntConst(ty, 1);
        q = MakeTmpBinary(0x52d, ty, q, c, Tuple::InsertBefore, t)->dst;
        q = MakeTmpBinary(0x537, ty, q, h, Tuple::InsertBefore, t)->dst;
        --sh;
    }
    if (sh > 0) {
        c = MakeIntConst(ty, sh);
        q = MakeTmpBinary(0x52d, ty, q, c, Tuple::InsertBefore, t)->dst;
    }
    Tuple *m = MakeTmpBinary(0x52e, ty, t->src->next, q->dst, Tuple::InsertBefore, t);
    MsGenMulShift(m);
    q = MakeTmpBinary(0x52d, ty, x, m->dst, Tuple::InsertBefore, t);
    // store the quotient into t and drop it
    Tuple *d = t->dst;
    d->src = q;
    d->dst = 0;
    Remove(t);
}

