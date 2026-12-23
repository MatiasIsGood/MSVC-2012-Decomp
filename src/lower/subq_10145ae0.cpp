// build: /O2
// LoLegalize: replace the machine operands of a tuple and run the legalization helpers.
#include "tuple.h"

struct tagFUNC {
    char field_0[0xe4];
    unsigned field_e4;          // 0xe4
};
struct LOOPEQS {
    int pairs[4];
};

extern const __int64 Opcode_dope[];
extern const unsigned char g_10006908[];
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) tagFUNC *tls_dccc;

Tuple *__fastcall LoMdReplaceOperand(Tuple *t, Tuple *op,
                                     Tuple *(__fastcall *replace)(Tuple *, Tuple *, Tuple *));
Tuple *__fastcall LoMdLoadOprToReg(Tuple *t, Tuple *operand);
int __fastcall LoMdGetOpeqPairs(Tuple *t, LOOPEQS *out);
unsigned long __fastcall LoMOVorLEA(Tuple *t);
void __fastcall LoRiscifyIndir(Tuple *instr, Tuple *t, Tuple *from);
void __fastcall LoMdLegalizeSimpleInstr(Tuple *t);
void __fastcall LoMdLegalizeNotSimpleInstr(Tuple *t);
void __fastcall PogoMdLegalize(Tuple *t);

// @ 0x10145ae0 open 82% layout: the profile's frame (and esp,-8) and block order are missing; /O2 is the build that matches best, then regalloc (op spilled, pairs indexed ebp-relative instead of [esp+ebx*8])
void __fastcall LoLegalize(Tuple *t)
{
    unsigned op = t->opcode;
    if (op == 0 || op >= 0x4f5)
        return;    Tuple *p = t->dst;
    while (p) {
        if (p->kind == 6) {
            Tuple *q = t->src;
            while (q && Tuple::CmpLeafs(q, p) != 0)
                q = q->next;
            LoRiscifyIndir(t, p, q);
        }
        p = LoMdReplaceOperand(t, p, Tuple::ReplaceDst)->next;
    }
    p = t->src;
    while (p) {
        if (p->kind == 6 || p->kind == 5) {
            if (p->src && p->src->kind != 1)
                p->src = LoMdLoadOprToReg(t, p->src);
            if (p->dst && p->dst->kind != 1)
                p->dst = LoMdLoadOprToReg(t, p->dst);
        }
        p = LoMdReplaceOperand(t, p, Tuple::ReplaceSrc)->next;
    }
    unsigned idx = op * 0xb;
    if (g_10006908[idx] == 0)
        LoMdLegalizeSimpleInstr(t);
    else
        LoMdLegalizeNotSimpleInstr(t);
    if (Opcode_dope[t->opcode] & 0x40) {
        LOOPEQS eqs;
        int n = LoMdGetOpeqPairs(t, &eqs);
        while (n > 0) {
            Tuple *src = t->src;
            int k = eqs.pairs[n * 2 - 1] - 1;
            while (k > 0) {
                src = src->next;
                k--;
            }
            n--;
            Tuple *dst = t->dst;
            k = eqs.pairs[n * 2] - 1;
            while (k > 0) {
                dst = dst->next;
                k--;
            }
            if (Tuple::CmpLeafs(dst, src) != 0) {
                if ((Opcode_dope[t->opcode] & 0x1000) && src == t->src &&
                    Tuple::CmpLeafs(src->next, dst) == 0) {
                    Tuple::SwapSrcs(t);
                    break;
                }
                src = LoMdLoadOprToReg(t, src);
                Tuple *u = Tuple::MakeUnary(LoMOVorLEA(src), dst->type, dst, src,
                                            Tuple::InsertAfter, t);
                Tuple::ReplaceAndUnlinkDst(t, dst, src);
                Tuple::Free(dst);
            }
        }
    }
    if (tls_1073c != 0 && (tls_dccc->field_e4 & 0x20000) == 0)
        PogoMdLegalize(t);
}
