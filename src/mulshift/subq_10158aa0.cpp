// Signed divide by a constant: q = mulhi(n, M) (+/- n) >> s, plus the sign bit.
#include "tuple.h"

struct Magic {
    int m;                          // 0x00
    int mhi;                        // 0x04
    int s;                          // 0x08
};

extern int g_103e81c4;
extern int g_103e81c8;
extern int g_103e81bc;
extern int g_103e81cc;

Magic *__fastcall MsGetSignedMagic64(int dlo, int dhi);
Tuple *__fastcall MsCreateMulHi(unsigned short ty, Tuple *dst, Tuple *a, Tuple *b, Tuple *where);
void __fastcall MsGenMulShift(Tuple *t);
int __fastcall CanEnreg(TupleType *type);
Tuple *__fastcall SymMakeTmpVar(TupleType *type);
Tuple *__fastcall MakeReg(unsigned long op, TupleType type, Tuple *extra);
int __fastcall EquivType(Tuple *a, Tuple *b);
Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
void __fastcall Volatilize(Tuple *t, int flag);
void __fastcall SymSetSyDef(Tuple *sym);
Tuple *__fastcall Copy(Tuple *t, int pool);
Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int a);
int __fastcall MdmPutShorteningConverts(Tuple *t);

// @ 0x10158aa0 open 47% other: adapted from the 2005 source (MSVC-2005-Decomp/c2/mulshift.c:703) to the 2012 magic-64 and tuple-builder calls; the mulhi fix-up and shortening-convert branches differ, and the original is profile-split
void __fastcall MsSignedDivide(Tuple *t)
{
    Tuple *count = t->src->next;
    int dlo = count->field_28;
    int dhi = count->field_2c;
    Magic *mg = MsGetSignedMagic64(dlo, dhi);
    int m = mg->m;
    int mhi = mg->mhi;
    int sh = mg->s;
    Tuple *x = t->src;
    Tuple *c;
    Tuple *tmp;
    Tuple *n;
    Tuple *hi;
    Tuple *r;
    Tuple *q;
    Tuple *sign;
    Tuple *sum;
    Tuple *qt;
    Tuple *dstLeaf;
    Tuple *k31;
    Tuple *tq;
    TupleType ty;

    ty.bits = 0x1004;
    // n = x (copied to a temp)
    tmp = MakeUnary(0x510, ty, x, t, Tuple::InsertBefore, t);
    if (*(unsigned *)((char *)x + 0x1c) & 0x40)
        Volatilize(tmp, 0);
    n = tmp->dst;
    // hi = mulhi(n, M)
    c = MakeIntConst(ty, 0);
    *(int *)((char *)c + 0x28) = m;
    dstLeaf = SymMakeTmpVar(&ty);
    Tuple *reg = MakeReg(0x4fb, ty, dstLeaf);
    hi = MsCreateMulHi(0x1004, reg, n, c, t);
    q = hi->dst;
    // correct for a magic number of the opposite sign
    if (dhi >= 0) {
        if ((dhi > 0 || dlo != 0) && mhi < 0)
            q = MakeTmpBinary(0x52c, ty, q, n, Tuple::InsertBefore, t)->dst;
    } else if (mhi >= 0 && (mhi > 0 || m != 0)) {
        q = MakeTmpBinary(0x52d, ty, q, n, Tuple::InsertBefore, t)->dst;
    }
    if (sh != 0) {
        c = MakeIntConst(ty, sh);
        q = MakeTmpBinary(0x530, ty, q, c, Tuple::InsertBefore, t)->dst;
    }
    // q += (unsigned)q >> 31
    tmp = MakeUnary(0x510, ty, q, t, Tuple::InsertBefore, t);
    if (*(unsigned *)((char *)q + 0x1c) & 0x40)
        Volatilize(tmp, 0);
    tq = tmp->dst;
    k31 = MakeIntConst(ty, 0x1f);
    ty.bits = 0x2004;
    dstLeaf = SymMakeTmpVar(&ty);
    reg = MakeReg(0x4fb, ty, dstLeaf);
    r = MakeTmpBinary(0x52e, ty, tq, k31, Tuple::InsertBefore, t);
    sign = r->dst;
    ty.bits = 0x1004;
    dstLeaf = SymMakeTmpVar(&ty);
    reg = MakeReg(0x4fb, ty, dstLeaf);
    sum = MakeTmpBinary(0x52c, ty, tq, sign, Tuple::InsertBefore, t);
    qt = sum->dst;

    // store the quotient into t and drop it
    Tuple *d = t->dst;
    d->src = qt;
    d->dst = 0;
    Tuple::Remove(t, 0);
}
