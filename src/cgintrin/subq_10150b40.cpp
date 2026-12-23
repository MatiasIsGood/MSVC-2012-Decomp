// build: /GS
// @ 0x10150b40 open 85% regalloc: the original uses an 8-aligned esp frame (forceable: frame align on gives 384 of 420 bytes) and different registers; a few instructions still differ (the second dword of the packed value, the x87 double temp, a 16-bit mask). Body: packs constant args into one vector constant tuple.
// CgiMMCombineConstantArgs: packs the constant arguments of an intrinsic call
// into one vector constant tuple, cgintrin.obj.
#include "tuple.h"

Tuple *CgiGetConstArg(Tuple *, Tuple *);
Tuple *MscMakeVectorConstTuple(TupleType, unsigned char *);
unsigned long LoMoveOpcode(TupleType);
unsigned long MapOpcode(unsigned long);
extern "C" void __fastcall _FMrt_r4(double *, float *);

void __fastcall CgiMMCombineConstantArgs(Tuple *t, int n, Tuple **const args, int flag)
{
    Tuple *constantArgs[32];
    TupleType type = t->type;
    int i;

    for (i = 0; i < n; i++)
        constantArgs[i] = CgiGetConstArg(t, args[i]);
    int size = (unsigned short)args[0]->type.bits & 0xfff;
    unsigned vec[8] = {0};
    union { __int64 q; int i[2]; double d; } val;
    int k = n - 1;
    for (i = 0; i < n; i++, k--) {
        Tuple *a = constantArgs[i];
        if (!a)
            continue;
        int idx = flag ? i : k;
        if (a->kind == 8) {
            if (size == 4)
                _FMrt_r4((double *)&a->field_24, (float *)vec + idx);
            else {
                val.d = *(double *)&a->field_24;
                ((double *)vec)[idx] = val.d;
            }
        } else {
            val.i[0] = a->field_28;
            val.i[1] = a->field_2c;
            switch (size) {
            case 1:
                ((unsigned char *)vec)[idx] = (unsigned char)val.i[0];
                break;
            case 2:
                ((unsigned short *)vec)[idx] = (unsigned short)val.i[0];
                break;
            case 4:
                vec[idx] = val.i[0];
                break;
            default:
                ((__int64 *)vec)[idx] = val.q;
                break;
            }
        }
    }
    Tuple *v = MscMakeVectorConstTuple(type, (unsigned char *)vec);
    t->opcode = MapOpcode(LoMoveOpcode(type));
    Tuple::AppendSrc(t, v);
}

