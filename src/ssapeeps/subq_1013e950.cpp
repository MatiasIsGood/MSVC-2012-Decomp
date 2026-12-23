// build: ltcg
// Replaces the memory operand leaf of t by a register that provably holds the same value.
#include "ssa.h"

void __fastcall PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition);
int __fastcall EquivType(unsigned *a, unsigned b);

struct tagBLOCK;
struct Leaf {
    char pad_0[0xc];
    unsigned char kind;          // 0x0c
    char pad_d[3];
    unsigned short type;         // 0x10
    char pad_12[6];
    Tuple *field_18;             // 0x18
    char pad_1c[4];
    unsigned field_20;           // 0x20
    void *field_24;              // 0x24
    int field_28;                // 0x28
    int field_2c;                // 0x2c
};
struct Base { char pad[0x10]; int field_10; };

extern __declspec(thread) void *tls_11cd0;      // CleanSsaDefTable
extern unsigned g_103e7370, g_103e736c, g_103e7368;

int __fastcall MscCanReplaceMemWithReg(Tuple *, Tuple *, int, int);
int __fastcall CleanSsaProveDef1Eq2(unsigned def1, unsigned def2, unsigned width, unsigned bits);
Tuple *__fastcall Copy(Tuple *t, int pool);
void __fastcall set_ssa_DefNo(Tuple *t, unsigned value);

// @ 0x1013e950 open 56% regalloc: the original inlines CleanSsaProveDef1Eq2/Copy/PpSsaTupReplaceSrc with a 0x14 frame and 187 cold bytes; the type-equivalence sub-block is only approximated here
int __fastcall CleanSsaMdSubstMem(Tuple *t, tagBLOCK *block, Tuple *leafT, unsigned *in)
{
    Leaf *leaf = (Leaf *)leafT;
    if (*(int *)&leafT->block & 0x100)
        return 0;
    if (!MscCanReplaceMemWithReg(t, leafT, 0, 1))
        return 0;
    unsigned char kind = leaf->kind;
    if ((1 << kind) & 6) {
        if (kind == 1) {
            Tuple *reg = (Tuple *)leaf->field_28;
            if (reg && reg->kind == 1 && (((unsigned char *)RegAttrib)[reg->field_20 * 4] & 4))
                return 0;
        }
    } else if (!((1 << kind) & 0x60)) {
        return 0;
    }
    if (!leaf->field_18)
        return 0;

    Tuple *def;
    Tuple *d = PpSsaFindDef(leafT, &def);
    if (!d)
        return 0;
    unsigned ord = (unsigned)def->field_14 >> 2;
    Tuple *ordDef = ((Tuple **)tls_11cd0)[ord];
    Base *leafSym = (Base *)leaf->field_24;
    Base *defSym = (Base *)ordDef->field_24;
    if (defSym->field_10 != leafSym->field_10)
        return 0;

    for (unsigned i = 0; i < 0x21; i++) {
        unsigned cand = in[i];
        if (cand == 0xffffffff || cand == 0)
            continue;
        unsigned size = leaf->type & 0xfff;
        if (!CleanSsaProveDef1Eq2(cand, size, ord, 0))
            continue;
        Tuple *src = ((Tuple **)tls_11cd0)[cand];
        unsigned c1 = (leaf->type >> 12) & 0x1f;
        unsigned c2 = (src->type >> 12) & 0x1f;
        if ((c1 == 5) != (c2 == 5))
            return 0;
        if (EquivType((unsigned *)&leaf->type, g_103e7370)
            || EquivType((unsigned *)&leaf->type, g_103e736c)
            || EquivType((unsigned *)&leaf->type, g_103e7368)) {
            if (c1 != c2)
                continue;
        }
        if (EquivType((unsigned *)&src->type, g_103e7370)
            || EquivType((unsigned *)&src->type, g_103e736c)
            || EquivType((unsigned *)&src->type, g_103e7368)) {
            if (c1 != c2)
                continue;
        }
        Tuple *cp = Copy(src, 0);
        cp->field_14 &= ~3;
        set_ssa_DefNo(cp, 0);
        ((Leaf *)cp)->field_18 = (Tuple *)((Tuple **)tls_11cd0)[cand];
        PpSsaTupReplaceSrc(t, cp, leafT);
        return 1;
    }
    return 0;
}
