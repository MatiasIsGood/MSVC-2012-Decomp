// @ 0x101735e0 open 42% other: the 2008-only body is a state machine over three tuples (35+ interleaved blocks) that could not be recovered from the listing; the entry block, kind/size dispatch and 64-bit term arithmetic follow the original, the term assignments per path do not
// Decides whether a loop needs a duplicated zero-trip test: compares the
// branch tuple, the induction value and the limit of the loop (lur.obj).
// Partial reconstruction: the entry block, the kind/size dispatch and the
// 64-bit term arithmetic follow the original; the exact term assignments on
// each path are not recovered.
#include "lur.h"

struct LurTerms {
    char field_0[0x30];
    __int64 count;                                 // 0x30: a signed tally
    Tuple *cmp;                                    // 0x38
    Tuple *lhs;                                    // 0x40
    Tuple *rhs;                                    // 0x44
};

#define LUR ((LurTerms *)loop->lur)

__forceinline int IsConst(Tuple *t)
{
    return t->kind == 7;
}

int __fastcall LurNeedDuplicateZeroTripTest(tagLOOP *loop, unsigned char a, unsigned char b,
                                            unsigned char c, unsigned char d, unsigned char e)
{
    unsigned q;
    unsigned char k1, k2;
    __int64 ivLo, ivHi, limLo, limHi, stepLo, stepHi;
    int x1, off;

    if (LUR->count > 0) {
        // The loop is already known to run: only the term shapes are checked.
        Tuple *t1 = LUR->cmp;
        Tuple *t2 = LUR->lhs;
        Tuple *t3 = LUR->rhs;
        unsigned size = t3->type.bits & 0xfff;
        if (IsConst(t1)) {
            if ((int)t3->field_28 != t1->field_28)
                return 0;
            return 1;
        }
        if (!IsConst(t2))
            return 0;
        if (size == 4) {
            if ((int)t3->field_28 + 1 + t2->field_28 == 0)
                return 0;
        } else if (size == 8) {
            ivLo = (unsigned)t3->field_28;
            ivHi = t3->field_2c;
            ivLo += (unsigned)t2->field_28;
            ivHi += t2->field_2c;
            ivLo += 1;
            ivHi += 0;
            if ((ivLo | ivHi) != 0)
                return 0;
        }
        if (loop->flags_4c & 2)
            return 1;
        return 0;
    }

    Tuple *t1 = LUR->cmp;
    Tuple *t2 = LUR->lhs;
    Tuple *t3 = LUR->rhs;
    unsigned size = t3->type.bits & 0xfff;
    if (size != 4)
        return 0;
    if (!IsConst(t1))
        return 0;
    x1 = t1->field_28;
    k1 = (unsigned char)t1->kind;
    k2 = (unsigned char)t2->kind;
    if (k2 == 7)
        return 0;

    ivLo = q;
    ivHi = q;
    stepLo = size;
    stepHi = q;
    limLo = t3->field_28;
    limHi = t3->field_2c;

    if (a == b) {
        if (k1 == 7)
            return 0;
        if (k2 != 7) {
            ivLo = q;
            ivHi = q;
        }
    }
    if (a == c)
        return 0;

    if (IsConst(t2)) {
        if (size == 4) {
            if ((int)limLo != x1)
                return 0;
            if ((int)limLo + 1 == x1)
                return 1;
            return 0;
        }
        if (size != 8)
            return 0;
        ivLo += stepLo;
        ivHi += stepHi;
        if ((ivLo | ivHi) != 0)
            return 0;
        return 1;
    }

    if (size == 4) {
        off = (int)limLo;
        if (k2 == d) {
            if (off == x1)
                return 1;
        }
        if (k2 == b) {
            if (off + 1 == x1)
                return 1;
        }
        if (off == x1)
            return 0;
        if (off + 1 == x1)
            return 0;
        return 1;
    }

    if (size == 8) {
        __int64 lim = *(__int64 *)&t3->field_28;
        __int64 iv = (ivLo << 32) | (unsigned)ivHi;
        if (iv + stepLo == lim)
            return 1;
        iv += stepLo;
        iv += 1;
        if (iv == lim)
            return 1;
        if (iv == 1)
            return 0;
        if (lim == iv)
            return 0;
        return 1;
    }
    return 0;
}
