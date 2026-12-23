// cgintrin.obj: absolute value of an SSE float/double value.
#include "tuple.h"

struct tagSYMBOL;

#pragma warning(disable: 4483)
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsDoubleMask@@@@QAEPAUtagSYMBOL@@XZ")();
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsFloatMask@@@@QAEPAUtagSYMBOL@@XZ")();

__forceinline tagSYMBOL *AbsDoubleMask()
{
    return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsDoubleMask@@@@QAEPAUtagSYMBOL@@XZ")();
}

__forceinline tagSYMBOL *AbsFloatMask()
{
    return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsFloatMask@@@@QAEPAUtagSYMBOL@@XZ")();
}

tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *);
void __fastcall ItfAddPasForTmpVar(tagSYM *);
Tuple *__fastcall LoMakeTmpVarReg(TupleType);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// @ 0x10150e10 open 95% schedule: the original pushes the MakeBinary where/fn arguments before the nested SymMakeEquiv call, ours pushes them after MakeSym; the _t/_uv frame slots are also swapped (forced layout 0,1,3,2 + sswap gets within 37 bytes)
Tuple *__fastcall CgiFloatAbs(Tuple *t, Tuple **out)
{
    TupleType type = t->type;
    unsigned long size = type.bits & 0xfff;
    tagSYM *uv;
    unsigned long op, unary;
    if ((unsigned short)size != 8) {
        uv = SymMakeUserVar(AbsFloatMask());
        op = 0xe;
        unary = 0x159;
    } else {
        uv = SymMakeUserVar(AbsDoubleMask());
        op = 0xd;
        unary = 0x154;
    }
    ItfAddPasForTmpVar(uv);
    Tuple *tmp = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(unary, type, tmp, *out, Tuple::InsertBefore, t);
    tagSYM *eq = SymMakeEquiv(uv, type, size, 0);
    Tuple *sym = Tuple::MakeSym(0x4fd, type, eq);
    Tuple::MakeBinary(op, type, tmp, tmp, sym, Tuple::InsertBefore, t);
    return Tuple::MakeUnary(unary, type, t->dst, tmp, Tuple::InsertBefore, t);
}
