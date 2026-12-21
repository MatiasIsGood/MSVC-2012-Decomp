// build: ltcg
// Delete dead producers before a branch. The SSA and register paths use different use lists.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    int field_18;
};

struct SsaUse {
    unsigned count;
    unsigned field_4, field_8;
};
struct BranchState {
    char field_0[0xdd28];
    int field_dd28;
    char field_dd2c[0x114cc - 0xdd2c];
    SsaUse *uses;
    char field_114d0[0x123f4 - 0x114d0];
    int field_123f4;
};
__declspec(thread) BranchState tls_0;
extern const TupleType g_103e7364;
void MdmRemoveJumpTableCode(Tuple *);
Tuple *SduRemoveNoEffectDef(Tuple *);
void WvmDeleteExpression(Tuple *, unsigned long);
Tuple *PpSsaFindDef(Tuple *, Tuple **);
int MscIsTupCopy(Tuple *, int);

// The linker can discard Remove's unused second argument with the body visible.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// FindReg leaves the register operand in edx for the next iteration.
__declspec(noinline) Tuple *Tuple::FindReg(Tuple *list, tagSYM *reg)
{
    for (; list; list = list->next)
        if (list->kind == KIND_REG && list->reg == reg)
            break;
    return list;
}

static __forceinline void removeCopy(Tuple *operand)
{
    Tuple *value;
    Tuple *def = PpSsaFindDef(operand, &value);
    if (def && MscIsTupCopy(def, 0) && tls_0.uses[(unsigned)value->field_14 >> 2].count == 1)
        Tuple::Remove(def, 0);
}

static __forceinline bool isRegisterOrSymbol(Tuple *t)
{
    return ((1u << (t->kind & 31)) & 6) != 0;
}

static __forceinline void removeRegisterDef(Tuple *instr)
{
    Tuple *operand = instr->src;
    if (!operand || !operand->reg)
        return;

    tagSYM *reg = operand->reg;
    Tuple *def = instr->prev;
    for (; def; def = def->prev) {
        operand = Tuple::FindReg(def->dst, reg);
        if (operand)
            break;
    }
    if (reg->kind == 1) {
        operand->sym = reg;
    } else {
        if (reg->kind == 2 || Tuple::QuerySideEffectHelper(def, 1))
            return;
        Tuple *dst = def->dst;
        while (dst && dst->kind == KIND_REG)
            dst = dst->next;
        if (dst)
            return;
        Tuple::RemoveDst(def, operand);
    }
    Tuple::Remove(instr, 0);
}

// @ 0x10184900 open 91% frame: the original has an extra stack slot and separates register and SSA cleanup
void __fastcall FgRemoveDeadCodeBeforeBranch(Tuple *branch)
{
    if (branch->kind == 0x13)
        MdmRemoveJumpTableCode(branch);

    Tuple *prev = Tuple::FindPrevInstr(branch);
    if (!prev)
        return;

    if (tls_0.field_dd28) {
        if (prev->opcode == 0x577 && (prev->flags & 0x10))
            removeRegisterDef(prev);

        for (Tuple *src = branch->src; src; ) {
            Tuple *next = src->next;
            if (isRegisterOrSymbol(src) && src->sym->field_18) {
                SduRemoveNoEffectDef(src);
                // The helper can replace the operand kind and its flags.
                if (!isRegisterOrSymbol(src) || !(src->operandFlags & 0x80))
                    Tuple::RemoveSrc(branch, src);
            }
            src = next;
        }
        return;
    }

    if (branch->kind == 0x13) {
        if (tls_0.field_123f4)
            WvmDeleteExpression(branch->prev, 0x66e);
        return;
    }
    if (tls_0.field_123f4) {
        WvmDeleteExpression(branch->prev, branch->opcode);
        return;
    }

    tagSYM *reg = branch->src->next->reg;
    Tuple *dst = Tuple::FindDstRegInterf(prev, reg);
    if (!dst || prev->dst->next)
        return;
    int matches = TupleType::EquivType(dst->type, g_103e7364);
    if (!matches)
        return;
    if (prev->opcode == 0x12) {
        removeCopy(prev->src);
        removeCopy(prev->src->next);
    }
    Tuple::Remove(prev, 0);
}
