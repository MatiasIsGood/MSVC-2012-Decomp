// QuesTryCMovPattern (question.obj): price or build a cmov lowering of the ?: in t.
#include "tuple.h"

struct tagSYM {
    char pad_0[0x18];
    Tuple *definition;              // 0x18
    char pad_1c[4];
};

// The thread's compiler state (Speed at +0xdd08).
extern __declspec(thread) char tls_8[];

extern unsigned char TupCCUnsigned[];
extern unsigned char TupCCInverse[];
extern unsigned char TupCCEncode[];
extern unsigned short MdCCToCMovccInstr[];
extern unsigned char g_1000613a[];
extern unsigned char g_1000613c[];
extern unsigned char g_1000613e[];
extern unsigned char g_1000614a[];
extern Tuple *g_103fa834;

Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
Tuple *__fastcall SzoRetypeLeaf(Tuple *t, unsigned short ty, int flag);
Tuple *__fastcall SymMakeEquiv(tagSYM *s, Tuple *t);
Tuple *__fastcall LoCorrectRelativeCCForNanCompare(Tuple *a, unsigned char cc, int b);
Tuple *__fastcall MakeReg(unsigned long op, TupleType type, Tuple *a, Tuple *b);
void __fastcall InsertBefore(Tuple *a, Tuple *b);

// @ 0x100468b0 open 44% partial: only the entry tests, the pricing tables and the cmov emit
// sequence are decoded; the three pattern arms (constant pairs, swap, byte-register vs
// full-register) are not reconstructed.
Tuple *__fastcall QuesTryCMovPattern(Tuple *t, unsigned *cost, int doit)
{
    Tuple *cond = t->src;
    Tuple *armA = cond->next;
    Tuple *armB = armA->next;
    tagSYM *csym = (tagSYM *)cond->sym;
    Tuple *def = csym->definition;
    unsigned char cc = (unsigned char)t->field_3c;
    unsigned char f3d = ((unsigned char *)t)[0x3d];
    unsigned baseType = (def->type.bits >> 12) & 0x1f;
    char *state = tls_8;

    __assume(state != 0);
    if (baseType == 2)
        cc = TupCCUnsigned[cc];
    if (doit == 0) {
        *cost = g_1000613e[*(int *)&state[0xdd08] == 0];
        if (t->type.bits == 1)
            *cost = g_1000613c[*(int *)&state[0xdd08] == 0];
        else
            *cost = g_1000613a[*(int *)&state[0xdd08] == 0];
        if (armB->kind == 7 || armA->kind == 7)
            *cost = g_1000614a[*(int *)&state[0xdd08] == 0] + *cost;
        return 0;
    }
    {
        Tuple *dst = t->dst;
        unsigned char enc = TupCCEncode[cc];
        unsigned cmovcc = MdCCToCMovccInstr[enc];
        Tuple *tmp1 = LoMakeTmpVarReg(dst->type);
        Tuple *tmp2 = LoMakeTmpVarReg(dst->type);
        Tuple *res;

        cc = (unsigned char)LoCorrectRelativeCCForNanCompare(def, cc, f3d == 0);
        res = Tuple::MakeUnary(cmovcc, dst->type, tmp1, armB, InsertBefore, t);
        Tuple::AppendSrc(res, cond);
        Tuple::AppendSrc(res, tmp1);
        Tuple::MakeUnary(0x13b, dst->type, tmp2, armB, InsertBefore, t);
        MakeReg(0x4fb, dst->type, SymMakeEquiv(csym, tmp2), 0);
        return res;
    }
}
