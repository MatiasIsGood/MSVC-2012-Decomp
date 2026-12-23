// reader.obj: insert the conversions needed to bring a tuple to a wanted type.
// Logic follows the 2005 reference (MSVC-2005-Decomp/c2/reader.c:4566); names are the 2012
// ones read off this object's listing.
#include "tuple.h"

struct tagSYMBOL;
struct tagSYM {
    TupleType type;                                    // 0x00
    tagSYMBOL *symbol;                                 // 0x04
    unsigned char kind;                                // 0x08
    unsigned char field_9, field_a, field_b;
    tagSYM *base;                                      // 0x0c
    tagSYM *nextEquiv;                                  // 0x10
    char field_14[4];
    Tuple *definition;                                 // 0x18
};
struct tagMOD { char pad_0[0x444]; unsigned field_444; };

extern __declspec(thread) tagMOD *tls_850;
extern TupleType g_103ea4b4;
extern TupleType g_103ea4bc;

Tuple *__fastcall const_cvt(Tuple *, TupleType, int);
Tuple *__fastcall Copy(Tuple *, int);
int __fastcall HasVolatileSrc(Tuple *);
int __fastcall HasVolatileDst(Tuple *);
Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeIntConst(TupleType, int);
void __fastcall InsertListAfter(Tuple *, Tuple *);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
tagSYM *__fastcall SymMakeTmpReg(TupleType);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
void __fastcall SymFree(tagSYM *);
void __fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
void __fastcall Unlink(Tuple *);
void __fastcall Free(Tuple *);
int __fastcall MdmPutShorteningConverts();

// @ 0x10149ae0 open 39% regalloc: the conversion ladder follows the 2005 reference but the 2012 narrowing/widening path and its many early exits are simplified (no jumps in source), so the block layout and register allocation differ
Tuple *__fastcall RdrAddCvts(Tuple **pv, TupleType ty, Tuple **where)
{
    Tuple *res = 0;
    Tuple *v = *pv;
    TupleType vt;
    unsigned cty, cvt;

    if (((1 << v->kind) & 0x380) != 0) {
        Tuple *c = const_cvt(v, ty, 0);
        if (c != 0) {
            *pv = c;
            return 0;
        }
    }
    int isVol = 0;
    if ((1 << v->kind) & 0x7e) {
        if (v->flags & 0x40)
            isVol = 1;
    } else if ((v->flags & 1) && (HasVolatileSrc(v) || HasVolatileDst(v))) {
        isVol = 1;
    }
    if (isVol) {
        vt = (*pv)->type;
        if (((vt.bits >> 12) & 0x1f) == 6 || ((vt.bits >> 12) & 0x1f) == 7) {
            Tuple *sz;
            sz = (Tuple *)0;
            res = MakeTmpMbUnary(0x527, vt, *pv, MakeIntConst(g_103ea4b4, vt.bits & 0xfff), InsertListAfter, *where);
        } else {
            res = MakeTmpUnary(0x514, vt, *pv, InsertListAfter, *where);
        }
        *where = res;
        *pv = res->dst;
    }
    v = *pv;
    vt = v->type;
    if (ty.bits == vt.bits)
        return 0;
    if ((tls_850->field_444 & 4) &&
        (((ty.bits >> 12) & 0x1f) == 6 || ((ty.bits >> 12) & 0x1f) == 7 ||
         ((vt.bits >> 12) & 0x1f) == 6 || ((vt.bits >> 12) & 0x1f) == 7)) {
        if (v->flags & 0x10)
            *pv = Copy(v, 0);
        (*pv)->type = ty;
        if ((1 << (*pv)->kind) & 6)
            (*pv)->sym = SymMakeEquiv((*pv)->sym, ty, ty.bits & 0xfff, 0);
        return 0;
    }
    cty = (ty.bits >> 12) & 0x1f;
    cvt = (vt.bits >> 12) & 0x1f;
    if (cty == 5 || cty == 0xd || cty == 0xe || cty == 0xf) {
        if (cvt == 5 || cvt == 0xd || cvt == 0xe || cvt == 0xf) {
            if (((vt.bits ^ ty.bits) & 0xfff) == 0)
                return res;
            *where = MakeTmpUnary(0x514, ty, *pv, InsertListAfter, *where);
            *pv = (*where)->dst;
            return *where;
        }
        if ((vt.bits & 0xfff) < 4) {
            res = MakeTmpUnary(0x514, g_103ea4bc, *pv, InsertListAfter, *where);
            *where = res;
            *pv = res->dst;
        }
        *where = MakeTmpUnary(0x514, ty, *pv, InsertListAfter, *where);
        *pv = (*where)->dst;
        return res != 0 ? res : *where;
    }
    if (cvt == 5) {
        Tuple *c = MakeTmpUnary(0x514, vt, *pv, InsertListAfter, *where);
        *where = c;
        if ((*pv)->kind == 1 && (*pv)->sym->kind == 3 && (*pv)->sym->definition != 0 &&
            (*pv)->sym->definition->opcode == 0x517 && (tls_850->field_444 & 4) == 0) {
            Tuple *pd = (*pv)->sym->definition;
            ReplaceSrc(c, c->src, pd->src);
            Unlink(pd);
            Free(pd);
        }
        *pv = c->dst;
        return c;
    }
    {
        Tuple *vt2 = *pv;
        unsigned sv = vt2->type.bits & 0xfff, st = ty.bits & 0xfff;
        unsigned ctt = (vt2->type.bits >> 12) & 0x1f;

        if (st < sv) {
            if (sv < 5 && MdmPutShorteningConverts() == 0) {
                // widen
                if ((st >= 5 && sv <= 3)) {
                    res = RdrAddCvts(pv, g_103ea4bc, where);
                } else if ((st != sv || st > 3 || (cty == 1) == ((vt2->type.bits & 0xf000) == 0x1000))) {
                    if ((*pv)->flags & 0x10)
                        *pv = Copy(*pv, 0);
                    (*pv)->type = ty;
                    if ((1 << (*pv)->kind) & 6)
                        (*pv)->sym = SymMakeEquiv((*pv)->sym, ty, ty.bits & 0xfff, 0);
                    return res;
                }
            }
        } else if (st == sv) {
            if ((st != sv || st > 3 || (cty == 1) == ((vt2->type.bits & 0xf000) == 0x1000))) {
                if ((*pv)->flags & 0x10)
                    *pv = Copy(*pv, 0);
                (*pv)->type = ty;
                if ((1 << (*pv)->kind) & 6)
                    (*pv)->sym = SymMakeEquiv((*pv)->sym, ty, ty.bits & 0xfff, 0);
                return res;
            }
        }
        (void)ctt;
        if (st >= 5 && sv <= 3)
            res = RdrAddCvts(pv, g_103ea4bc, where);
        *where = MakeTmpUnary(0x514, ty, *pv, InsertListAfter, *where);
        *pv = (*where)->dst;
        return res;
    }
}
