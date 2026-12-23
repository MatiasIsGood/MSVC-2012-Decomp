// @ 0x10147fb0 open 52%
// build: /GS
#include "tuple.h"

extern TupleType g_103ea4b8;
extern TupleType g_103ea4d8;
extern TupleType g_103ea4dc;
extern __declspec(thread) int tls_dd30;   // FromInlining
extern unsigned long security_cookie;
void security_check_cookie(unsigned long);
void __fastcall warning(int, int);
int __fastcall FPMOperationIsAllowed(int);
int __fastcall FMrt_r4(float *, void *);
int __fastcall FMrt_trunc(double *, int);
Tuple *__fastcall MakeFloatConst(TupleType, void *);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
void __fastcall Free(Tuple *);
long __fastcall allshl(long, long, int);
long __fastcall allshr(long, long, int);
long __fastcall aullshr(long, long, int);
int __fastcall TupFixIval(int, TupleType);

Tuple *__fastcall const_cvt(Tuple *v, TupleType ty, Tuple *where)
{
    TupleType vt = v->type;
    Tuple *nc;

    if (((1 << ty.BaseType()) & 0x1e) != 0 || ty.BaseType() == 3 || ty.BaseType() == 4) {
        // to an integer / pointer type
        int iv;
        int bad;
        if (((1 << vt.BaseType()) & 0x1e) != 0 || vt.BaseType() == 3 || vt.BaseType() == 4) {
            v->field_28 = TupFixIval(v->field_28, ty);
            v->type = ty;
            return v;
        }
        if ((ty.bits & 0xfff) == 8)
            return 0;
        if ((ty.bits & 0xf000) == 0x1000) {
            bad = FMrt_trunc((double *)&v->field_24, (int)ty.bits & 0xfff);
            iv = v->field_28;
        } else {
            iv = v->field_28;
            bad = 0;
        }
        if (bad != 0 && tls_dd30 == 0)
            warning(2, 0x2f4);
        nc = MakeIntConst(ty, iv);
    } else if (((1 << vt.BaseType()) & 0x1e) != 0) {
        // integer to float
        int iv;
        if ((vt.bits & 0xfff) == 8)
            return 0;
        iv = v->field_28;
        FMrt_r4((float *)&v->field_24, &iv);
        nc = MakeFloatConst(ty, &v->field_24);
    } else {
        // float to float: only under a strict model
        if (!FPMOperationIsAllowed(0xf))
            return 0;
        if (ty.bits == vt.bits)
            return v;
        if (!FPMOperationIsAllowed(2))
            return 0;
        if (ty.bits == 0x5004) {
            float f;
            if (FMrt_r4(&f, &v->field_24) != 0 && tls_dd30 == 0)
                warning(2, 0x2f4);
            *(float *)&v->field_24 = f;
        }
        v->type = ty;
        return v;
    }
    if (where == 0)
        Free(v);
    else
        ReplaceSrc(where, v, nc);
    nc->type = ty;
    return nc;
}
