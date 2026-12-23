// wpatd: on-the-fly SSA constant propagation.
// @ 0x1007ae20 open 88% regalloc: TLS base and the loop index swap registers (esi), one extra spilled TLS pointer, plus a 4-byte frame pad and the profile's block order
#include "tuple.h"

struct tagSYM;
struct s_realt;

struct tagSYM {
    char pad_0[0xc];
    tagSYM *base;               // 0xc
    tagSYM *equivNext;          // 0x10
    char pad_14[4];
    Tuple *def;                 // 0x18
};

struct tagWPACONSTINFO {
    unsigned char kind;         // 0
    char field_1[7];
    union {
        __int64 ival;           // 8
        s_realt *fval;          // 8
    } v;
};

struct SSAUSE {
    Tuple **slot;               // 0
    Tuple *instr;               // 4
};

struct SSAUSEVEC {
    unsigned count;             // 0
    unsigned field_4;           // 4
    SSAUSE *uses;               // 8
};

extern tagWPACONSTINFO *g_103f985c;
extern __declspec(thread) SSAUSEVEC *tls_114cc;
extern __declspec(thread) int tls_114e4;

int WpaSSAConstPropOptOnFlyIsUseless(Tuple *instr, Tuple *operand);
int WpaSSAConstPropConstArgs(Tuple *instr);
void SsaRemoveAllUses(Tuple *t);
void SsaAddAllUses(Tuple *t);
Tuple *OptExpr(Tuple *t);
void SymSetSyDef(tagSYM *sym, Tuple *t);

// The register kinds of a leaf as a bit mask.
static __forceinline int RegKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Every use reads the thread-local table pointer again.
static __forceinline SSAUSEVEC *SsaVecs()
{
    __assume(tls_114cc != 0);
    return tls_114cc;
}

void __fastcall WpaSSAConstPropOptOnFly(unsigned int n)
{
    unsigned i = 0;
    if (SsaVecs()[n].count == 0)
        return;
    do {
        Tuple **slot = SsaVecs()[n].uses[i].slot;
        Tuple *ins = SsaVecs()[n].uses[i].instr;
        if (!WpaSSAConstPropOptOnFlyIsUseless(ins, *slot)) {
            int clearedDef = 0;
            Tuple *c;
            SsaRemoveAllUses(ins);
            tagWPACONSTINFO *ci = &g_103f985c[n];
            if (ci->kind == 1)
                c = Tuple::MakeIntConst((*slot)->type, ci->v.ival);
            else
                c = Tuple::MakeFloatConst((*slot)->type, ci->v.fval);
            Tuple::ReplaceSrc(ins, *slot, c);
            if (WpaSSAConstPropConstArgs(ins)) {
                int kindMask = RegKindMask(ins->dst);
                if (kindMask && ins->dst->sym->def != 0) {
                    ins->dst->sym->def = 0;
                    clearedDef = 1;
                }
                Tuple *tmp = Tuple::MakeTmpReg(ins->dst->type);
                Tuple::AppendDst(ins, tmp);
                if (tmp->sym->base->equivNext == 0)
                    tmp->sym->def = ins;
                else
                    SymSetSyDef(tmp->sym, ins);
                Tuple *odst = ins->dst;
                Tuple::UnlinkDst(ins, odst);
                tls_114e4 = 0;
                ins = OptExpr(ins);
                for (Tuple *s = ins->src; s; s = s->next)
                    s->ud_link = 0;
                Tuple::AppendDst(ins, odst);
                Tuple::RemoveDst(ins, ins->dst);
                odst->ud_link = ins;
                if (clearedDef)
                    ins->dst->sym->def = ins;
                tls_114e4 = 1;
            }
            SsaAddAllUses(ins);
        }
        if (SsaVecs()[n].uses[i].slot == slot)
            i++;
    } while (i < SsaVecs()[n].count);
}
