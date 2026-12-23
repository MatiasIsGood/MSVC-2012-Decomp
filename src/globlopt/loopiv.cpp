// Induction-variable regeneration, classification and combination.
#include "loptint.h"

// @ 0x1015e210 open layout: the original has a late test on the base type of the bound and moves the region-constant path into a cold block; the build folds both into the main line
Tuple *LoptMakeIVorRC(TupleType type, unsigned long kind, Tuple *symTuple, Tuple *other)
{
    unsigned long op = LoptTranslateOpcode(type.bits);
    Tuple *created = MakeHshSym(op, type, symTuple, 0, (void *)kind);
    tagSYM *sym = (tagSYM *)created->field_24;
    if (*(unsigned short *)((char *)sym + 0x3a) & 3)
        return created;
    if (tls_ddd0 != (Tuple *)-1) {
        ((Tuple *)tls_ddd4)->dst = (Tuple *)sym;
        tls_ddd4 = (Tuple *)sym;
        sym->field_34 = (void *)-1;
    } else {
        tls_ddd0 = (Tuple *)sym;
    }
    if (!LoptIsRegionConstant(symTuple)) {
        sym->field_3a |= 1;
        SbvSetBit(tls_dd8c, (unsigned long)sym->field_20);
        SbvSetBit(tls_de14, (unsigned long)sym->field_20);
        *(unsigned char *)((char *)sym + 0xb) |= 4;
        if (!LoptCanWidenInductionVariable(symTuple)) {
            if ((1 << symTuple->kind) & 6)
                HshAddToKillList((tagSYM *)symTuple->field_24, (Tuple *)sym);
            if (other && ((1 << other->kind) & 6))
                HshAddToKillList((tagSYM *)other->field_24, (Tuple *)sym);
        }
        return created;
    }
    sym->field_3a |= 2;
    if (!LoptRegionConstRequiresReg(symTuple)
        && (!other || !LoptRegionConstRequiresReg(other))) {
        unsigned short bits = sym->field_3a;
        bits ^= (bits << 2 ^ bits) & 4;
        sym->field_3a = bits;
        SbvSetBit(tls_dd94, (unsigned long)sym->field_20);
    }
    return created;
}

// @ 0x10159ab0 open regalloc: the build keeps the two operands in edi/esi with a different spill set; the original rereads the combine data and the candidate through its frame slots
bool LoptCombineInductionVariablesCommonBase(tagLOOP *loop, tagFUNC *func,
                                             IVCombineData &data, IVCombineData &other,
                                             bool flag)
{
    char *o = (char *)&other;
    Tuple *a = (Tuple *)((char *)loop + 0);
    Tuple *b = (Tuple *)*(void **)(o + 0);
    Tuple *sum = LoptCalcBinary(0x52d, (Tuple *)a->src, (Tuple *)b->src, 0);
    Tuple *base = LoptGetCommonBase(sum, (Tuple *)a->src, (Tuple *)b->src,
                                    (Tuple *)b->src, 0);
    if (!base)
        return false;
    bool combine = (DataAt(&data, 0x11) != 0 || DataAt(&data, 0x10) != 0
                    || DataAt((void *)o, 0x11) != 0 || DataAt((void *)o, 0x10) != 0);
    if (!combine)
        return flag;
    void *slot = *(void **)(o + 0);
    *(void **)(o + 0x10) = slot;
    Tuple *x = Copy(LoptCalcBinary(0x52d, (Tuple *)((Tuple *)base->src)->dst,
                                   (Tuple *)((Tuple *)a->src)->next, 0), 0);
    Tuple *y = Copy(LoptCalcBinary(0x52d, (Tuple *)((Tuple *)base->src)->dst,
                                   (Tuple *)((Tuple *)b->src)->next, 0), 0);
    if (x->opcode == 0x510 && y->opcode == 0x510) {
        LoptReplaceInductionVariable(loop, x, y, (Tuple *)*(void **)(o + 0x10), 0);
        *(unsigned char *)((char *)loop + 0x18) = 1;
        if (y->opcode == 0x510) {
            LoptReplaceInductionVariable(loop, y, x, (Tuple *)*(void **)(o + 0x10), 0);
            *(unsigned char *)(o + 0x18) = 1;
            Tuple *cand = LoptGetCandidate();
            if (cand)
                LoptAddScratch(cand);
        }
    }
    Free(x);
    Free(y);
    if (!*(unsigned char *)((char *)loop + 0x18))
        return true;
    return false;
}

// @ 0x101abb40 open layout: the original moves the small-constant call sequence into a cold piece; the build keeps the four MakeTmpBinary calls in line with a different stack-argument order
Tuple *LoptCountLimitCalculator(Tuple *iv, Tuple *a, Tuple *b,
                                TupleType type, unsigned char f1, unsigned char f2,
                                unsigned char f3, unsigned char f4)
{
    LoptCalcClear();
    unsigned char last = *(unsigned char *)((char *)tls_index + 0xdde0);
    ChangeLeafType(a, type);
    Tuple *one = MakeIntConst(type, 1);
    Tuple *t1 = MakeTmpBinary(0x52d, type, one, a, InsertBefore, 0);
    Tuple *t2 = MakeTmpBinary(0x52e, type, t1->dst, b, InsertBefore, 0);
    Tuple *t3 = MakeTmpBinary(0x52c, type, t2->dst, a, InsertBefore, 0);
    Tuple *t4 = MakeTmpBinary(0x52d, type, t3->dst, b, InsertBefore, 0);
    Tuple *result = t4;
    if (!f1) {
        if (f3) {
            SduReplicatePureTree(result->dst, (void *)&f1, (void *)&f4);
            LoptCalcClear();
            if (f1) {
                InsertBefore((Tuple *)*(void **)((char *)result->dst + 4), (Tuple *)last);
            }
        }
    } else {
        int cond = f4 != 0;
        Tuple *n = MakeIntConst(type, cond);
        result = MakeTmpBinary((unsigned long)(cond + 0x52c), type, n, b, InsertBefore, 0);
    }
    return result;
}
