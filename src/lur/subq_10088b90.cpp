// Is the cycle ending at instr (an OPRET of a symbol) a secondary linear IV; if so record it.
#include "lur.h"

// A node of the loop's secondary induction-variable list (loop+0x44).
struct SecondaryIv {
    Tuple *iv;          // 0x00
    Tuple *step;        // 0x04
    Tuple *stride;      // 0x08
    int dominates;      // 0x0c
    int postDominates;  // 0x10
    SecondaryIv *next;  // 0x14
};

// A node of the SCC cycle list.
struct LurInstrNode {
    Tuple *instr;       // 0x00
    int pad_04;         // 0x04
    LurInstrNode *next; // 0x08
};

extern __declspec(thread) LurInstrNode *tls_efcc;
extern __declspec(thread) LurInstrNode *tls_efd0;

void __fastcall LurGatherCycle(tagLOOP *loop, Tuple *t);
Tuple *__fastcall LurDeriveInitial(tagLOOP *l, Tuple *t, __int64 *q, Tuple **r, int *s, int h);
int __fastcall LurTmpRestrictToSi32(Tuple *t);
int __fastcall LurAdmissibleConstIvInc(Tuple *t);
Tuple *__fastcall LurDeriveStep(LurInstrNode *cycle, __int64 *step);
char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10088b90 open
int __fastcall LurClassifySecondaryLinearCycle(tagLOOP *loop, Tuple *instr)
{
    LurInstrNode *p;
    Tuple *t;
    Tuple *ivInstr = 0;
    Tuple *init = 0;
    Tuple *stepT;
    Tuple *constant = 0;
    SecondaryIv *c;
    __int64 initVal = 0;
    __int64 stepVal = 0;
    int initOk = 0;
    int cnt1 = 0, cnt2 = 0;
    unsigned op;

    tls_efcc = 0;
    tls_efd0 = 0;
    LurGatherCycle(loop, instr);
    p = tls_efcc;
    if (p == 0)
        return 0;
    do {
        t = p->instr;
        op = t->opcode;
        if (op != 0x529 && op != 0x510 && op != 0x52c && op != 0x52d)
            return 0;
        if (op == 0x510 && Tuple::CmpLeafs(t->dst, instr->dst) != 0)
            return 0;
        if (p->instr->opcode == 0x529) {
            init = LurDeriveInitial(loop, p->instr, &initVal, &constant, &initOk, 1);
            cnt1++;
            if (cnt1 > 2)
                return 0;
        }
        t = p->instr;
        if (t->opcode == 0x52c || t->opcode == 0x52d) {
            if (!LurTmpRestrictToSi32(t))
                return 0;
            cnt2++;
            if (cnt2 > 1)
                return 0;
            if (!LurAdmissibleConstIvInc(t))
                return 0;
            ivInstr = t;
        }
        p = p->next;
    } while (p);
    if (cnt1 != 0 && init != 0 && ivInstr != 0 && (t == 0 || t == tls_efcc->instr)) {
        stepT = LurDeriveStep(tls_efcc, &stepVal);
        if (stepVal != 0 && instr->dst->type.IsCompatibleWith(ivInstr->type)) {
            c = (SecondaryIv *)getmem(0x16, sizeof(SecondaryIv));
            c->iv = Tuple::Copy(instr->dst, 0);
            c->step = Tuple::Copy(stepT, 0);
            c->stride = ivInstr;
            if (c->iv->type.BaseType() == 6 || c->iv->type.BaseType() == 7)
                c->iv->type = ivInstr->type;
            c->next = *(SecondaryIv **)&loop->field_44;
            *(SecondaryIv **)&loop->field_44 = c;
            return 1;
        }
    }
    return 0;
}
