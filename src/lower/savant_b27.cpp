// Legalizing the operands of a machine instruction (lower.obj).
#include "tuple.h"

extern signed char g_10006909[], g_10006911[], g_10006912[];
extern signed char g_1000690a[], g_1000690b[], g_1000690c[];

tagSYM *__fastcall SymMakeTmpVar(TupleType type);
Tuple *__fastcall MakeReg(unsigned long opcode, TupleType type, tagSYM *a, tagSYM *b);
void __fastcall LoMdAddCopy(Tuple *a, Tuple *b, Tuple *c);
Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *dst, Tuple *with);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *src, Tuple *with);
Tuple *__fastcall ReplaceAndUnlinkSrc(Tuple *t, Tuple *a, Tuple *b);
unsigned long __fastcall LoMOVorLEA(Tuple *t);

// @ 0x101468c0 open 88%
void __fastcall LoMdLegalizeSimpleInstr(Tuple *t)
{
    int idx = t->opcode * 11;
    Tuple *opr;
    int c;

    if (g_10006911[idx]) {
        Tuple *dst = t->dst;
        if (g_10006909[idx] == 0 && dst->kind != 1) {
            TupleType type = dst->type;
            Tuple *reg = MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
            LoMdAddCopy(dst, reg, t);
            ReplaceDst(t, dst, reg);
        }
    }

    int n = g_10006912[idx];
    if (n < 1)
        return;

    opr = t->src;
    c = g_1000690a[idx + (opr->kind != 7) * 3];
    if (opr->kind != 1) {
        if (c == 0 || (c == 1 && t->dst->kind != 1) || (c == 4 && ((1 << opr->kind) & 0x18))) {
            TupleType type = opr->type;
            Tuple *reg = MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
            Tuple::MakeUnary(LoMOVorLEA(opr), reg->type, reg, opr, Tuple::InsertAfter, t->prev);
            Tuple *q = Tuple::ReplaceAndUnlinkSrc(t, opr, reg);
            Tuple::Free(opr);
            opr = q;
        }
    }

    if (n < 2)
        return;
    opr = opr->next;
    c = g_1000690b[idx + (opr->kind != 7) * 3];
    if (opr->kind != 1) {
        if (c == 0 || (c == 2 && t->src->kind != 1)) {
            TupleType type = opr->type;
            Tuple *reg = MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
            LoMdAddCopy(reg, opr, t->prev);
            opr = Tuple::ReplaceSrc(t, opr, reg);
        }
    }

    if (n < 3)
        return;
    opr = opr->next;
    c = g_1000690c[idx + (opr->kind != 7) * 3];
    if (opr->kind != 1) {
        if (c == 0 || (c == 6 && t->src->next->kind != 1)) {
            TupleType type = opr->type;
            Tuple *reg = MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
            LoMdAddCopy(reg, opr, t->prev);
            Tuple::ReplaceSrc(t, opr, reg);
        }
    }
}
