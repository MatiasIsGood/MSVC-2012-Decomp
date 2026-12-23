// @ 0x10150e10 open 91% frame: our frame is 4 bytes larger (sub esp,0x18 vs 0x14) and the block order differs
// CgiFloatAbs: absolute value of an SSE float/double constant (cgintrin.obj).
#include "tuple.h"

struct tagSYMBOL {};
struct tagSYM {
    int field_0;
    int field_4;
    union {
        int field_8;
        struct {
            unsigned char byte_8;
            unsigned char flags;
            unsigned char field_a;
            unsigned char field_b;
        };
    };
    tagSYM *field_c;
    tagSYM *field_10;
    tagSYM *field_14;
    Tuple *field_18;
};

// These SingletonPtr conversions ignore their this pointer and return the absolute-value mask symbol.
// Declared as free functions because the original calls them without setting up a this pointer.
#pragma warning(disable: 4483)
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsDoubleMask@@@@QAEPAUtagSYMBOL@@XZ")();
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsFloatMask@@@@QAEPAUtagSYMBOL@@XZ")();

tagSYM *SymMakeUserVar(tagSYMBOL *);
void ItfAddPasForTmpVar(tagSYM *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
Tuple *LoMakeTmpVarReg(TupleType);
void InsertBefore(Tuple *, Tuple *);

Tuple *CgiFloatAbs(Tuple *t, Tuple **out)
{
    TupleType type = t->type;
    unsigned long size = type.bits & 0xfff;
    tagSYM *sym;
    unsigned long op, op2;
    if ((unsigned short)size == 8) {
        sym = SymMakeUserVar(__identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsDoubleMask@@@@QAEPAUtagSYMBOL@@XZ")());
        op2 = 0xd;
        op = 0x154;
    } else {
        sym = SymMakeUserVar(__identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsFloatMask@@@@QAEPAUtagSYMBOL@@XZ")());
        op2 = 0xe;
        op = 0x159;
    }
    ItfAddPasForTmpVar(sym);
    Tuple *r = LoMakeTmpVarReg(type);
    Tuple *u = Tuple::MakeUnary(op, type, r, *out, InsertBefore, t);
    tagSYM *e = SymMakeEquiv(sym, type, size, (long)Tuple::InsertBefore);
    Tuple *s = Tuple::MakeSym(0x4fd, type, e);
    Tuple *b = Tuple::MakeBinary(op2, type, u, s, 0, InsertBefore, t);
    Tuple::MakeUnary(op, type, r, b, InsertBefore, t->dst);
    return r;
}

