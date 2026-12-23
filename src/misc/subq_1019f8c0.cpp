// @ 0x1019f8c0 open 69% regalloc: prologue scheduling and register homes differ; the three conversion variants and the tail block are not wired exactly. Profile-split block order
// MscCxxGenVirtBaseHelper: builds the tuples for a virtual-base conversion (misc.obj),
// reconstructed from the listing.
#include "tuple.h"

extern TupleType g_103e8170, g_103e8168;
struct tagSYM {
    TupleType type;
    char field_4[8];
    tagSYM *base;
    char field_10[0x18];
    tagSYM *reg;
    int field_2c;
};
void __fastcall RdrSetUnionAccess(Tuple *t);
void __fastcall RdrAddCvts(TupleType *dst, TupleType *src);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, long off, TupleType type);

Tuple *__fastcall MscCxxGenVirtBaseHelper(Tuple *a, Tuple *b, int c, int d, unsigned char e, Tuple *f)
{
    Tuple *x = a;
    Tuple *y = b;
    unsigned n = 0xfff;
    if (a == b)
        y = Tuple::Copy(b, 0);
    if (d) {
        // variant using the copied tuple
        n = y->type.bits & 0xfff;
        TupleType tt;
        tt.bits = n;
        Tuple *ic = Tuple::MakeIntConst(tt, c);
        Tuple *bin = Tuple::MakeTmpBinary(0x52c, y->type, y, ic, Tuple::InsertBefore, f);
        y = bin->dst;
        RdrSetUnionAccess(bin);
        n = 0xfff;
    }
    if (d) {
        // variant using b
        n = b->type.bits & 0xfff;
        TupleType tt;
        tt.bits = n;
        Tuple *ic = Tuple::MakeIntConst(tt, c);
        Tuple *bin = Tuple::MakeTmpBinary(0x52c, b->type, b, ic, Tuple::InsertBefore, f);
        b = bin->dst;
    }
    RdrSetUnionAccess(b);
    RdrSetUnionAccess(y);
    switch (y->kind) {
    case 3:
    case 5:
        break;
    case 6:
    case 7: {
        Tuple *u = Tuple::MakeTmpUnary(0x510, y->type, y, Tuple::InsertBefore, f);
        x = u->dst;
        break;
    }
    default: {
        Tuple *ind = Tuple::MakeIndir(0x4fe, g_103e8170, (tagSYM *)0, 0, y, 0, 0, e);
        n = ind->type.bits & 0xfff;
        TupleType tt;
        tt.bits = n;
        Tuple *ic = Tuple::MakeIntConst(tt, c);
        Tuple *bin = Tuple::MakeTmpBinary(0x52c, ind->type, ind, ic, Tuple::InsertBefore, f);
        RdrSetUnionAccess(bin);
        Tuple *ind2 = Tuple::MakeIndir(0x4fe, g_103e8168, (tagSYM *)0, 0, bin->dst, 0, 0x1ff, 0);
        TupleType t2, t3;
        t2.bits = x->type.bits & 0xfff;
        t3.bits = ind2->type.bits & 0xfff;
        TupleType t4;
        t4.bits = t3.bits;
        RdrAddCvts(&t2, &t4);
        Tuple *bin2 = Tuple::MakeTmpBinary(0x52c, x->type, ind2, (Tuple *)t2.bits, Tuple::InsertBefore, f);
        RdrSetUnionAccess(bin2);
        return bin2;
    }
    }
    Tuple *ex = y;
    Tuple::ChangeToExtract(ex);
    ex->type = g_103e8170;
    if (ex->kind == 2) {
        tagSYM *sym = ex->sym;
        if ((sym->type.bits & 0x1f000) == 0x6000) {
            long off = sym->reg->field_2c - sym->base->field_2c;
            ex->sym = SymMakeEquiv(sym->base, off, g_103e8170);
        }
    }
    return ex;
}
