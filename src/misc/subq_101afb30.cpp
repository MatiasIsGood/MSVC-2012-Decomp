// build: /GS
// @ 0x101afb30 open 93% regalloc: frame is 0x10 smaller (buffer at -0x24 not -0x28), t is kept in ebx instead of spilled to -0x2c, count/type/size rotate through esi/edi/ecx differently, float path branches the other way and the switch case order differs
#include "tuple.h"
#include "real_constant.h"

void __fastcall FMrt_r8(s_realt *src, void *dst);
void __fastcall FMrt_r4(s_realt *src, void *dst);
Tuple *__fastcall MscMakeVectorConstTuple(TupleType type, unsigned char *bytes);

struct IntConstTuple {
    char field_0[0x28];
    __int64 ival;
};

Tuple *__fastcall MscMakeRepConstTuple(Tuple *t, TupleType type, TupleType elem)
{
    union {
        unsigned char b[0x20];
        unsigned short w[0x10];
        unsigned d[8];
        unsigned __int64 q[4];
        float f[8];
        double dbl[4];
    } v;
    TupleType ty = type;
    TupleType es = elem;
    int count = (int)(ty.bits & 0xfff) / (int)(es.bits & 0xfff);

    if (t->kind == 8) {
        if ((es.bits & 0xfff) == 4) {
            FMrt_r4((s_realt *)((char *)t + 0x24), &v);
            for (int i = 1; i < count; i++)
                v.f[i] = v.f[0];
        } else {
            FMrt_r8((s_realt *)((char *)t + 0x24), &v);
            for (int i = 1; i < count; i++)
                v.dbl[i] = v.dbl[0];
        }
    } else {
        __int64 val = ((IntConstTuple *)t)->ival;
        switch (es.bits & 0xfff) {
        case 1:
            v.b[0] = (char)val;
            for (int i = 1; i < count; i++)
                v.b[i] = v.b[0];
            break;
        case 2:
            v.w[0] = (short)val;
            for (int i = 1; i < count; i++)
                v.w[i] = v.w[0];
            break;
        case 4:
            v.d[0] = (int)val;
            for (int i = 1; i < count; i++)
                v.d[i] = v.d[0];
            break;
        default:
            v.q[0] = val;
            for (int i = 1; i < count; i++)
                v.q[i] = v.q[0];
            break;
        }
    }
    return MscMakeVectorConstTuple(ty, v.b);
}
