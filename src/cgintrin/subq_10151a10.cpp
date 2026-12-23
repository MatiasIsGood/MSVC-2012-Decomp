// CgiUnrollBlockIntrin (cgintrin.obj): expands a block intrinsic, repeating a pattern over its operands.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;      // 0x08
};
struct tagBLOCK;

extern "C" void *__fastcall getmem(int pool, int size);
extern int SymExtractOpcode[];
extern TupleType g_103fa5e8;
extern "C" __int64 allmul(__int64, __int64);

int __fastcall CgiGetBlockIntrinArgAlign(Tuple *t, Tuple *other, int align, int flag);
int __fastcall MscGetSrcPasIndex(Tuple *t);
int __fastcall MscGetDstPasIndex(Tuple *t);
int __fastcall CgiGcpuBlockIntrinBreakAlignOracle(Tuple *t, Tuple *pp);
Tuple *__fastcall CgiFloatCopyCandidate(Tuple *a, Tuple *b);
Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a,
                            Tuple *b, unsigned int n, unsigned char cc);
Tuple *__fastcall MakeReg(unsigned long op, TupleType type, tagSYM *extra);
Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
tagSYM *__fastcall SymMakeEquiv(tagSYM *a, tagSYM *b, TupleType type, unsigned long, long);
unsigned char __fastcall get_kind(Tuple *t);
tagSYM *__fastcall get_reg(Tuple *t);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int a, int b);
Tuple *__fastcall LoMoveOpcode(Tuple *t, unsigned long op);
void __fastcall Init(void *p, int a, int b);
Tuple *__fastcall CgiSetupRepeatedPatternForBlockInit(Tuple *a, Tuple *b, Tuple *c, void *d);
Tuple *__fastcall CgiSetupXVal(Tuple *t, Tuple *a, int b);

// @ 0x10151a10 open 51% other: no reference source; reconstructed from the listing - the 0x96/0x97/0xac dispatch and the align/PAS/oracle/indir/equiv helper sequences are approximate, the repeated-pattern inits and the 97-byte cold area are not reproduced
Tuple *__fastcall CgiUnrollBlockIntrin(Tuple *t, Tuple **const pp)
{
    Tuple *a0 = pp[0];
    Tuple *a1 = pp[1];
    Tuple *a2 = pp[2];
    Tuple *a3 = pp[3];
    Tuple *a4 = pp[4];
    unsigned __int64 value = *(unsigned __int64 *)((char *)a2 + 0x28);
    Tuple *result = 0;
    int align = 8;
    int srcPas, dstPas;
    unsigned short which = t->intrinNum;

    if (which == 0x96) {
        a0 = pp[0];
        a3 = pp[3];
        srcPas = MscGetSrcPasIndex(t);
        dstPas = MscGetDstPasIndex(t);
        if (CgiGcpuBlockIntrinBreakAlignOracle(t, (Tuple *)pp))
            return CgiFloatCopyCandidate(a0, a1);
        Tuple *tmp = LoMakeTmpVarReg(g_103fa5e8);
        return MakeUnary(0x13b, g_103fa5e8, tmp, a1, Tuple::InsertBefore, t);
    }
    if (which == 0x97) {
        a1 = pp[1];
        a4 = pp[4];
        srcPas = MscGetSrcPasIndex(t);
        dstPas = MscGetDstPasIndex(t);
        if (CgiGcpuBlockIntrinBreakAlignOracle(t, (Tuple *)pp))
            return CgiFloatCopyCandidate(a0, a1);
        Tuple *tmp = LoMakeTmpVarReg(g_103fa5e8);
        return MakeUnary(0x13b, g_103fa5e8, tmp, a1, Tuple::InsertBefore, t);
    }
    if (which != 0xac)
        return 0;

    int argAlign = 0;
    if (a1->kind == 3) {
        int r1 = CgiGetBlockIntrinArgAlign(a1, a4, 8, 1);
        int r2 = CgiGetBlockIntrinArgAlign(a0, a3, 8, 1);
        if (r2 >= r1) {
            argAlign = CgiGetBlockIntrinArgAlign(a1, a4, 8, 1);
            srcPas = MscGetSrcPasIndex(t);
            dstPas = MscGetDstPasIndex(t);
            if (!CgiGcpuBlockIntrinBreakAlignOracle(t, (Tuple *)pp))
                result = CgiFloatCopyCandidate(a0, a1);
        }
    }
    if (a1->kind != 3) {
        tagSYM *reg = get_reg(a1);
        if (reg->kind == 1) {
            tagSYM *sub = RegGetSubReg(*(tagSYM **)((char *)a1 + 0x28), 0, 0);
            result = MakeReg(0x4fb, t->type, sub);
        }
    } else {
        tagSYM *reg = get_reg(a1);
        if (reg) {
            tagSYM *equiv = SymMakeEquiv(*(tagSYM **)((char *)a1 + 0x24), *(tagSYM **)((char *)a1 + 0x28),
                                        t->type, 0, 0);
            result = MakeReg(0x4fb, t->type, equiv);
        }
    }

    int size = *(unsigned short *)((char *)t + 0x40);
    value = (unsigned __int64)allmul((__int64)(int)(short)size, (__int64)value);
    srcPas = MscGetSrcPasIndex(t);
    dstPas = MscGetDstPasIndex(t);
    if (CgiGcpuBlockIntrinBreakAlignOracle(t, (Tuple *)pp)) {
        align = 8;
        if (a1->kind != 3) {
            Tuple *tmp = LoMakeTmpVarReg(g_103fa5e8);
            result = MakeUnary(0x13b, g_103fa5e8, tmp, a1, Tuple::InsertBefore, t);
            dstPas = MscGetDstPasIndex(t);
        }
        TupleType tt;
        Init(&tt, 2, align);
        Tuple *v = LoMakeTmpVarReg(g_103fa5e8);
        Tuple *pat = CgiSetupRepeatedPatternForBlockInit(a1, v, a0, Tuple::InsertBefore);
        result = MakeUnary(0x13b, g_103fa5e8, v, pat, Tuple::InsertBefore, t);
    } else {
        Tuple *tmp = LoMakeTmpVarReg(g_103fa5e8);
        result = MakeUnary(0x13b, g_103fa5e8, tmp, a1, Tuple::InsertBefore, t);
    }

    if (a1->kind == 3) {
        tagSYM *equiv = SymMakeEquiv(*(tagSYM **)((char *)a1 + 0x24), *(tagSYM **)((char *)a1 + 0x28),
                                    t->type, 0, 0);
        result = MakeSym(SymExtractOpcode[equiv->kind], t->type, equiv);
        result = LoMoveOpcode(result, 0x4fe);
    } else {
        Tuple *i = MakeIndir(0x4fe, t->type, *(tagSYM **)((char *)a1 + 0x24), 0, a0, a1, 0xff, 0);
        result = MakeIndir(0x4fe, t->type, *(tagSYM **)((char *)a1 + 0x24), 0, a0, a1, 0xff, 0);
        result = i;
    }
    return result;
}

