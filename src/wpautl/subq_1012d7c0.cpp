// build: ltcg /GS
// Turn "var cc c" into a low/high pair of constant leaves (wpautl.obj).
#include "tuple.h"

struct s_realt;
extern TupleType g_103f9884, g_103f9888, g_103f988c;
__int64 __fastcall MaxValForType(TupleType);
__int64 __fastcall MinValForType(TupleType);

struct FloatBits {
    unsigned __int64 q;
    int pad;
    unsigned short size;
};

// @ 0x1012d7c0 open 79% regalloc: frame 0x28 vs 0x24, argument homes and register roles differ; float-constant struct layout reconstructed
unsigned char __fastcall WpaSetRangeHelper(Tuple *c, Tuple *var, Tuple **lo, Tuple **hi,
                                           unsigned char *cc, unsigned char *swapped)
{
    TupleType ty = var->type;
    unsigned adj = 0;
    int isInt = ((1 << ((ty.bits >> 12) & 0x1f)) & 0x1e) != 0;

    *swapped = 0;
    if (isInt && *cc == 4) {
        adj = 1;
        *cc = 6;
    } else if (isInt && *cc == 3) {
        adj = 1;
        *cc = 5;
    } else if (*cc == 2) {
        *cc = 1;
        *swapped = 1;
    }
    if (*cc == 6 || *cc == 4) {
        // [c .. +inf)
        if (!isInt) {
            if (((1 << ((ty.bits >> 12) & 0x1f)) & 0x10) != 0) {
                FloatBits v;
                v.q = 0x7ff0000000000000ull;
                v.pad = 0;
                v.size = 8;
                *lo = c;
                *hi = Tuple::MakeFloatConst(g_103f988c, (s_realt *)&v);
            }
        } else {
            *lo = Tuple::MakeIntConst(g_103f9884, *(__int64 *)&c->field_28 + adj);
            *hi = Tuple::MakeIntConst(g_103f9884, MaxValForType(g_103f9884));
            if (ty.bits == g_103f9888.bits) {
                __int64 mx = MaxValForType(g_103f9888);
                if (*(__int64 *)&(*lo)->field_28 < mx)
                    return 0;
            }
        }
    } else if (*cc != 5 && *cc != 3) {
        *hi = c;
        *lo = c;
        return 1;
    } else {
        // (-inf .. c]
        if (!isInt) {
            if (((1 << ((ty.bits >> 12) & 0x1f)) & 0x10) != 0) {
                FloatBits v;
                v.q = 0xfff0000000000000ull;
                v.pad = 0;
                v.size = 8;
                *hi = c;
                *lo = Tuple::MakeFloatConst(g_103f988c, (s_realt *)&v);
            }
        } else {
            *hi = Tuple::MakeIntConst(g_103f9884, *(__int64 *)&c->field_28 - adj);
            *lo = Tuple::MakeIntConst(g_103f9884, MinValForType(g_103f9884));
            if (ty.bits == g_103f9888.bits) {
                __int64 mn = MinValForType(g_103f9888);
                if (*(__int64 *)&(*hi)->field_28 > mn)
                    return 0;
                *(__int64 *)&(*lo)->field_28 = mn;
            }
        }
    }
    return 1;
}
