// cgintrin.obj: CgiSetupXVal - set up the 128-bit X value of a conversion tuple.
#include "fleet/tuple_s032.h"

extern TupleType g_103fa5e8, g_103fa5dc, g_103fa5e0;
extern __declspec(thread) void *tls_113ec;
typedef void (__fastcall *TupleFn)(Tuple *, Tuple *);
void __fastcall InsertBefore(Tuple *, Tuple *);

Tuple *__fastcall LoMakeTmpVarReg(TupleType);
Tuple *__fastcall MakeInstrNoSrc(unsigned, TupleType, TupleFn, Tuple *);
__int64 __fastcall allshl(unsigned, unsigned, int);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
Tuple *__fastcall MakeUnary(unsigned, Tuple *, TupleType, Tuple *, TupleFn, Tuple *);
Tuple *__fastcall MakeBinary(unsigned, Tuple *, TupleType, Tuple *, Tuple *, TupleFn, Tuple *);
Tuple *__fastcall LoForceOprToType(Tuple *, Tuple *, TupleType, TupleType);
struct tagSYM_ { char field_0[0x28]; tagSYM_ *field_28; };
tagSYM_ *__fastcall RegGetSubReg(void *, int, int);
// @ 0x1014d300 open 76% frame: the original aligns the frame (and esp,-8, 0x1c locals) and moves the non-constant path to the cold area; the 64-bit shift loop and the MakeBinary fixup chain are only approximate
Tuple *__fastcall CgiSetupXVal(TupleType type, Tuple *a, Tuple *b)
{
    if (a->kind == 7) {
        int lo = a->field_28;
        int hi = a->field_2c;
        unsigned char n = (unsigned char)lo;
        if ((n | 0) == 0) {
            Tuple *tmp = LoMakeTmpVarReg(g_103fa5e8);
            MakeInstrNoSrc(0x110, g_103fa5e8, InsertBefore, b);
            return tmp;
        }
        __int64 acc = 0;
        int count = (type.bits & 0xfff) * 8;
        for (int i = 0; i < count; i += 8)
            acc += allshl(lo, (unsigned)hi, 8);
        Tuple *tmp = LoMakeTmpVarReg(type);
        Tuple *k = MakeIntConst(type, acc);
        MakeUnary(0x13b, tmp, type, k, InsertBefore, b);
        return tmp;
    }
    Tuple *tmp = LoMakeTmpVarReg(type);
    tagSYM_ *reg = RegGetSubReg((char *)tls_113ec + 0x64, (type.bits & 0xfff) * 8, 0);
    tmp->field_28 = (int)reg;
    if (type.bits == g_103fa5e8.bits) {
        Tuple *f = LoForceOprToType(a, b, g_103fa5dc, type);
        MakeUnary(0x160, tmp, g_103fa5e8, f, InsertBefore, b);
        Tuple *k = MakeIntConst(g_103fa5e8, 0x1010101);
        MakeBinary(0x163, tmp, g_103fa5e8, k, tmp, InsertBefore, b);
    } else {
        Tuple *f = LoForceOprToType(a, b, g_103fa5dc, type);
        MakeUnary(0x160, tmp, type, f, InsertBefore, b);
        if (type.bits != g_103fa5dc.bits) {
            MakeUnary(0x13b, tmp, type, f, InsertBefore, b);
            Tuple *k = MakeIntConst(g_103fa5dc, 8);
            MakeBinary(0x288, tmp, type, k, tmp, InsertBefore, b);
            MakeBinary(0x16d, tmp, type, f, tmp, InsertBefore, b);
        }
        if (type.bits != g_103fa5e0.bits) {
            MakeUnary(0x13b, tmp, type, b, InsertBefore, b);
            Tuple *k = MakeIntConst(g_103fa5dc, 0x10);
            MakeBinary(0x288, tmp, type, k, tmp, InsertBefore, b);
            MakeBinary(0x16d, tmp, type, f, tmp, InsertBefore, b);
        }
    }
    return tmp;
}


