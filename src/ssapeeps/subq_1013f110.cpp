// CleanSsaMdIsRedundantLoad (ssapeeps.obj): is t (a copy of a register or of a constant) redundant given the
// registers' current definitions in[]?
#include "tuple.h"

struct tagBLOCK;
struct SsaRegister {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[0x17];
    unsigned number;                // 0x20
    int offset;                     // guess: register offset used by the mov path
};

extern __declspec(thread) char tls_8[];

extern Tuple **CleanSsaDefTable;
extern void *CleanSsaDefToSet;
extern void *CleanSsaSetTable;

int __fastcall CleanSsaProveDef1Eq2(unsigned size, unsigned sdef, unsigned ddef, int flag);
int __fastcall CleanSsaProveDef1EqLeaf(void *set, unsigned def, unsigned size, Tuple *leaf);
int __fastcall CleanSsaHandleRedundantLoad(Tuple *t, unsigned def);
int __fastcall InstrFixesPartialStall(Tuple *t, SsaRegister *reg);
int __fastcall MscIsTupCopy(Tuple *t, int flag);
unsigned char __fastcall get_kind(void *b);
Tuple *__fastcall get_dst(Tuple *t);
Tuple *__fastcall get_src(Tuple *t);
Tuple *__fastcall Copy(Tuple *t, int pool);
void __fastcall set_ssa_DefNo(Tuple *t, unsigned no);
int __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);
void __fastcall PrependSrc(Tuple *t, Tuple *src);
unsigned __fastcall MapOpcode(unsigned op);
Tuple *__fastcall MakeIntConst(int type, __int64 value);
void __fastcall Free(Tuple *t);

static __forceinline int RegIdx(char *state, Tuple *x)
{
    SsaRegister *reg = (SsaRegister *)x->reg;
    return *(int *)&state[0x11ccc + reg->number * 4];
}

// @ 0x1013f110 open 45% regalloc: opcode dispatch (0x13b mov, 0x154/0x159/0x33e/0x342 mov-like, 0x2b5 high half), the two equivalence loops and the replacement sequence are decoded from the listing and the 2005 ssapeeps.c; the TLS register-index table and the set helpers are guesses
int __fastcall CleanSsaMdIsRedundantLoad(Tuple *t, tagBLOCK *b, unsigned *in)
{
    char *state = tls_8;
    Tuple *dst;
    Tuple *src;
    int i;

    __assume(state != 0);
    if (t->opcode == 0x13b) {
        // mov
        dst = t->dst;
        if (dst->kind != 1)
            return 0;
        src = t->src;
        if (src->kind == 1) {
            unsigned ddef = in[RegIdx(state, dst)];
            unsigned sdef = in[RegIdx(state, src)];
            if (ddef == 0xffffffffu || ddef == 0 || sdef == 0xffffffffu || sdef == 0)
                return 0;
            for (i = 0; i < 8; i++) {
                if (in[i] != 0xffffffffu && in[i] != 0 && CleanSsaProveDef1Eq2(dst->type.bits & 0xfff, sdef, ddef, 0)) {
                    SsaRegister *dreg = (SsaRegister *)dst->reg;
                    int o = ((SsaRegister *)CleanSsaDefTable[ddef]->reg)->offset;
                    if (dreg->offset == o && ((SsaRegister *)src->reg)->offset == o)
                        return CleanSsaHandleRedundantLoad(t, ddef);
                }
            }
            return 0;
        }
        if (src->kind != 3)
            return 0;
        if (dst->kind != 1)
            return 0;
        {
            unsigned ddef = in[RegIdx(state, dst)];
            if (ddef == 0xffffffffu || ddef == 0)
                return 0;
            for (i = 0; i < 8; i++) {
                if (in[i] != 0xffffffffu && in[i] != 0 && CleanSsaProveDef1EqLeaf(CleanSsaDefToSet, in[i], dst->type.bits & 0xfff, src))
                    return CleanSsaHandleRedundantLoad(t, ddef);
            }
            return 0;
        }
    }
    if (t->opcode == 0x154 || t->opcode == 0x159 || t->opcode == 0x33e || t->opcode == 0x342) {
        // xor r,r and the other mov-like forms
        if (!MscIsTupCopy(t, 0))
            return 0;
        return 0;
    }
    if (t->opcode == 0x2b5) {
        // the high half of a 64-bit value
        dst = t->dst;
        if (dst->kind != 1)
            return 0;
        src = t->src;
        if (src->kind != 1)
            return 0;
        {
            unsigned ddef = in[RegIdx(state, dst)];
            unsigned sdef = in[RegIdx(state, src)];
            if (ddef != 0xffffffffu && ddef != 0 && sdef != 0xffffffffu && sdef != 0) {
                for (i = 8; i < 16; i++)
                    if (in[i] != 0xffffffffu && in[i] != 0 && CleanSsaProveDef1Eq2(dst->type.bits & 0xfff, sdef, ddef, 0))
                        return CleanSsaHandleRedundantLoad(t, ddef);
            }
        }
        return 0;
    }
    return 0;
}
