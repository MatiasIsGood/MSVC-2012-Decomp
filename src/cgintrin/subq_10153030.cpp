// Unrolls an XMM block intrinsic into per-step moves.
#include "tuple.h"

// @ 0x10153030 open 24% type: only the entry/argument checks and the unroll skeleton reproduced; the XMM move generation loop is not
extern TupleType g_103fa5e8;
extern tagSYM *SymExtractOpcode[];

struct RegInfo {
    char pad[0x20];
    unsigned number;                // +0x20
};
struct tagSYM {
    char pad[8];
    unsigned char opcode;           // +8
    char pad2[3];
    RegInfo *info;                  // +0xc
};
struct Cover {
    char pad[0x24];
    tagSYM *sym;                    // +0x24
};

Tuple *__fastcall LoMakeTmpVarReg(TupleType);
Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
int __fastcall MscCheckForLargeTypeCoverage(Tuple *, int *);
int __fastcall CgiGetBlockIntrinArgAlign(Tuple *, int, int);
int __fastcall MscGetSrcPasIndex(Tuple *);
int __fastcall MscGetDstPasIndex(Tuple *);
void __fastcall Init(void *, int, int, int);
int __fastcall get_kind(Tuple *);
Tuple *__fastcall SymMakeEquiv(tagSYM *, int, TupleType);
Tuple *__fastcall MakeSym(unsigned long, TupleType, tagSYM *);
Tuple *__fastcall MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
Tuple *__fastcall SymMakeTmpVar(TupleType, int);
Tuple *__fastcall MakeReg(unsigned long, TupleType, Tuple *);
unsigned __fastcall LoUnalignedMoveOpcode(TupleType);
unsigned __fastcall LoMoveOpcode(TupleType);
__int64 __cdecl allmul(__int64, __int64);

Tuple *__fastcall CgiUnrollXMMBlockIntrin(Tuple *t, Tuple **const args)
{
    Tuple *result = 0;
    int step = (int)args[2]->reg;
    __int64 remain = args[2]->field_2c;
    if (t->intrinNum == 0x96)
        remain = allmul((__int64)t->field_40, step);
    Tuple *reg = args[1];
    if (reg->kind != 3) {
        Tuple *tmp = LoMakeTmpVarReg(g_103fa5e8);
        MakeUnary(0x13b, g_103fa5e8, tmp, args[1], Tuple::InsertBefore, t);
        reg = tmp;
    }
    int covered = 0;
    if (args[0]->kind == 3) {
        Cover *c = (Cover *)args[0];
        if (c->sym->info->number == step)
            covered = MscCheckForLargeTypeCoverage(t, &covered);
    }
    if (covered <= 0) {
        int align0 = CgiGetBlockIntrinArgAlign(t, 0x10, 1);
        int align1 = CgiGetBlockIntrinArgAlign(reg, 0x10, 1);
        int srcIdx = MscGetSrcPasIndex(t);
        int dstIdx = MscGetDstPasIndex(t);
        __int64 offset = 0;
        while (remain >= (__int64)step) {
            (void)align0; (void)align1; (void)srcIdx; (void)dstIdx;
            remain -= step;
            offset += step;
        }
    }
    return result;
}
