// @ 0x1015b100 open 68% inline: the original inlines LoptBoundOk and the Ov* overflow checks (GoptIntCmpEval x2, __allrem cold) and spills bound/loop/cmp/ivs to [ebp-0x18..-0x28] (frame 0x28 vs 0x1c); the stack cc maps are kept as byte stores here
// build: /GS
// LoptOverflowIV from globlopt.obj: whether an induction variable's bound can be
// worked out without overflow, for the increment (up) and decrement (down) direction.
// LoptBoundOk and the Ov* checks are inlined here in the original.
#include "tuple.h"

struct tagLOOP;
struct tagBLOCK { char field_0[0x28]; tagBLOCK *field_28; char field_2c[0x80]; tagLOOP *field_ac; };
#pragma pack(push, 1)
struct tagSYM { char field_0[0x37]; tagSYM *field_37; };
#pragma pack(pop)

unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
Tuple *__fastcall LoptGetIVInitialValue(Tuple *t, tagLOOP *loop);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
Tuple *__fastcall LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop);
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int isSigned, unsigned size, unsigned char cond);

// The two condition-code maps the original keeps in stack locals.
int __fastcall LoptOverflowIV(Tuple *ivs, Tuple *cmp, Tuple *bound, tagLOOP *loop,
                             unsigned char up, unsigned char down, Tuple *extra)
{
    volatile unsigned char ccMapB[7] = {0, 2, 1, 6, 5, 4, 3};
    volatile unsigned char ccMapA[7] = {0, 1, 2, 4, 3, 6, 5};
    if (!up && !down)
        return 0;
    unsigned char isIV = LoptIsInductionVariable(ivs->src->next);
    Tuple *br = Tuple::FindUse(cmp, 0);
    unsigned char cc = br->condition & 0x1f;
    unsigned char blockDiff = (((tagBLOCK *)((tagSYM *)br->src->sym)->field_37)->field_28->field_ac != loop);
    if (isIV || blockDiff)
        return 0;
    if (up) {
        if (cc == 6 || cc == 4)
            return 0;
    }
    if (down) {
        if (cc == 3 || cc == 5)
            return 0;
    }
    if (cc == 2 || cc == 1) {
        if (!extra || extra->kind != 7)
            return 0;
    }
    Tuple *init = LoptGetIVInitialValue(cmp, loop);
    if (!LoptIsRegionConstant(init))
        return 1;
    if (!LoptIsRegionConstant(bound))
        return 0;
    Tuple *x = LoptCalcRegionConstantValue(init, loop);
    if (x->kind != 7)
        return 0;
    Tuple *y = LoptCalcRegionConstantValue(bound, loop);
    if (y->kind != 7)
        return 0;
    unsigned char c1 = ccMapA[cc];
    unsigned char c2 = ccMapB[c1];
    (void)c2;
    int lo = x->field_28, hi = y->field_28;
    if (GoptIntCmpEval(lo, hi, (ivs->type.bits & 0x1f000) == 0x1000, ivs->type.bits & 0xfff, 3))
        return 1;
    if (!down)
        return 0;
    if (GoptIntCmpEval(lo, hi, (ivs->type.bits & 0x1f000) == 0x1000, ivs->type.bits & 0xfff, 4))
        return 1;
    return 0;
}
