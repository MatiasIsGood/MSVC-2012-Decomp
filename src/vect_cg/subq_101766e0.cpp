// @ 0x101766e0 open 55% other: the vector-source/type equivalence checks, the vectorize/unvectorize type path and the intrinsic construction are reconstructed; the kind 0xc/0xd/0xe cold blocks and the exact branch order are approximated, and no 2005 counterpart exists.
// vect_cg.obj: generate the tuple of one vector conversion intrinsic.
#include "tuple.h"

struct SymLink {
    char field_0[0x10];
    int field_10;             // 0x10
};

struct tagSYM {
    char field_0[0xc];
    void *field_c;            // 0x0c
    char field_10[8];
    Tuple *field_18;          // 0x18
};

extern TupleType g_103e7368, g_103e736c, g_103e7370;

Tuple *__fastcall VECT_CgGetVectorSource(Tuple *);
TupleType __fastcall VECT_CgVectorizeType(TupleType, int, TupleType *);
TupleType __fastcall VECT_CgUnvectorizeType(TupleType);
Tuple *__fastcall MakeTmpReg(TupleType);
Tuple *__fastcall MakeTmpUnary(unsigned, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeUnary(unsigned, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeIntrinsic(unsigned short, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
int __fastcall match(unsigned, TupleType, TupleType, TupleType);
void __fastcall Init(TupleType *, int, int);
void __fastcall ReplaceAndUnlinkDst(Tuple *, Tuple *);
void __fastcall UnlinkSrc(Tuple *, Tuple *);
void __fastcall UnlinkDst(Tuple *);
void __fastcall Remove(Tuple *);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
void __fastcall InsertBefore(Tuple *, Tuple *);
void __fastcall InsertAfter(Tuple *, Tuple *);

enum ISA_AVAILABILITY { ISA_NA };

Tuple *__fastcall VECT_GenConvertIntrinsic(Tuple *t, int op, ISA_AVAILABILITY avail)
{
    Tuple *src = VECT_CgGetVectorSource(t->src);
    Tuple *dst = t->dst;
    TupleType srcType = src->type;
    TupleType dstType = dst->type;
    (void)op;
    (void)avail;

    if (TupleType::EquivType(dstType, g_103e7370) ||
        TupleType::EquivType(dstType, g_103e736c) ||
        TupleType::EquivType(dstType, g_103e7368)) {
        // already a vector type
        unsigned kind = (dstType.bits >> 12) & 0x1f;
        if (kind == 0xc || kind == 0xd || kind == 0xe) {
            if (t->src == src) {
                UnlinkDst(t);
                if (src == t->src)
                    UnlinkSrc(t, src);
                Remove(t);
            }
        }
    } else {
        TupleType vecType, elemType;
        unsigned kind = (dstType.bits >> 12) & 0x1f;
        vecType = VECT_CgVectorizeType(t->type, kind, 0);
        Tuple *reg = MakeTmpReg(vecType);
        if (((SymLink *)reg->sym->field_c)->field_10 != 0)
            return reg;
        reg->sym->field_18 = reg;
        TupleType sType, vType;
        sType = VECT_CgUnvectorizeType(srcType);
        vType = VECT_CgUnvectorizeType(vecType);
        unsigned sSize = sType.bits & 0xfff;
        unsigned vSize = vType.bits & 0xfff;
        if (vSize >= sSize) {
            unsigned op2 = match(0x514, srcType, dstType, elemType);
            Tuple *arg = MakeTmpUnary(0x50d, srcType, t->src, InsertBefore, t);
            Tuple *r = MakeIntrinsic((unsigned short)op2, reg->type, arg, InsertAfter, reg->dst);
            return r;
        } else {
            TupleType ty;
            unsigned size = (srcType.bits & 0xfff) * kind / (dstType.bits & 0xfff);
            Init(&ty, (int)((srcType.bits >> 12) & 0x1f), (int)size);
            reg->type = ty;
            Tuple *nr = MakeTmpReg(ty);
            ReplaceAndUnlinkDst(reg, nr);
            if (((SymLink *)reg->dst->sym->field_c)->field_10 == 0)
                reg->dst->sym->field_18 = reg;
            Tuple *u = MakeUnary(0x514, vecType, reg->dst, 0, InsertBefore, t);
            return u;
        }
    }
    return t;
}
