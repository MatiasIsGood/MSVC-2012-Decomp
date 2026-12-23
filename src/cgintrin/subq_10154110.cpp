// cgintrin.obj: the XMM loop of a block intrinsic, expanded step by step.
// No 2005/2008 reference; reconstructed from the listing.
#include "tuple.h"

struct tagSYM {
    char pad[0x1c];
    Tuple *prev;
};

struct AlignInfo {
    char pad[0x363];
    unsigned char align;            // +0x363
};

struct CgiThread {
    char pad_0[0x850];
    AlignInfo *alignInfo;           // +0x850
    char pad_854[0x44c];
    TupleType field_dca0;           // +0xdca0
    char pad_dca4[0x3750];
    char *field_113f4;              // +0x113f4
};

extern __declspec(thread) CgiThread tls_cgintrin;
extern TupleType g_103fa5e8;
extern TupleType g_103fa608;

Tuple *__fastcall LoMakeTmpVarReg(TupleType);
Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
Tuple *__fastcall MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
Tuple *__fastcall MakeReg(unsigned long, TupleType, tagSYM *);
Tuple *__fastcall MakeLabel(int);
Tuple *__fastcall MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
tagSYM *__fastcall SymMakeTmpVar(TupleType);
int __fastcall MscGetSrcPasIndex(Tuple *);
int __fastcall MscGetDstPasIndex(Tuple *);
void __fastcall Init(void *, int, int);
int __fastcall newlabel();
Tuple *__fastcall CgiUnrollBlockIntrin(Tuple *, Tuple **);
Tuple *__fastcall CgiUnrollXMMBlockIntrin(Tuple *, Tuple **);
Tuple *__fastcall CgiBlockIntrinToCallRemoveExtraSources(Tuple *);
Tuple *__fastcall ChangeToCall(Tuple *, unsigned long, Tuple *, unsigned char);
Tuple *__fastcall MakeUserAddr(tagSYM *);
Tuple *__fastcall LoLowerCall(Tuple *);
tagSYM *__fastcall libentry(tagSYM *, void *);
unsigned __fastcall LoMoveOpcode(TupleType);
unsigned __fastcall LoUnalignedMoveOpcode(TupleType);

// @ 0x10154110 open 60%
Tuple *__fastcall CgiXmmLoopForBlockIntrin(Tuple *t, Tuple **const pp, int *pFlag)
{
    CgiThread *ts = &tls_cgintrin;
    int align = ts->alignInfo->align;
    Tuple *a2 = pp[2];
    __int64 remain = *(long long *)((char *)a2 + 0x28);
    int step = (int)(remain & 0x7f);
    int nSteps = (int)(remain >> 7);

    if (remain <= 0x80) {
        if (align)
            return CgiUnrollXMMBlockIntrin(t, (Tuple **)pp);
        return CgiUnrollBlockIntrin(t, (Tuple **)pp);
    }
    int dstPas = MscGetDstPasIndex(t);
    int srcPas = MscGetSrcPasIndex(t);
    TupleType tt;
    Init(&tt, 0xc, 0x10);
    Tuple *r1 = LoMakeTmpVarReg(ts->field_dca0);
    MakeUnary(0x13b, ts->field_dca0, r1, pp[0], Tuple::InsertBefore, t);
    Tuple *r2 = LoMakeTmpVarReg(ts->field_dca0);
    MakeUnary(0x13b, ts->field_dca0, r2, pp[1], Tuple::InsertBefore, t);
    Tuple *reg, *val, *cnt, *var, *label, *br, *br2;
    if (r1) {
        reg = r1;
    } else {
        reg = LoMakeTmpVarReg(ts->field_dca0);
        MakeUnary(0x13b, ts->field_dca0, reg, r2, Tuple::InsertBefore, t);
        val = MakeBinary(0x16d, ts->field_dca0, reg, r2, Tuple::InsertBefore, t);
        Tuple *c = MakeIntConst(g_103fa5e8, 0xf);
        cnt = MakeBinary(0xa, g_103fa5e8, reg, c, Tuple::InsertBefore, t);
        var = LoMakeTmpVarReg(g_103fa608);
        var->field_28 = (int)ts->field_113f4 + 0x89e4;
        Tuple::AppendDst(cnt, var);
        var->sym->prev = val;
        label = Tuple::MakeLabel((tagSYMBOL *)newlabel());
        br = MakeBranch(0xff, 2, label, var, val, Tuple::InsertBefore, t);
        Tuple *r3 = LoMakeTmpVarReg(g_103fa5e8);
        MakeUnary(0x13b, g_103fa5e8, r3, (Tuple *)nSteps, Tuple::InsertBefore, label);
        MakeIntConst(g_103fa5e8, 0);
        (void)br2;
    }
    for (int i = 0; i < 0x80; i += 0x10) {
        MakeIndir(0x4fe, tt, (tagSYM *)ts, i, srcPas ? pp[0] : 0, 0, 0xff, 0);
        MakeIndir(0x4fe, tt, (tagSYM *)ts, i, dstPas ? pp[1] : 0, 0, 0xff, 0);
        SymMakeTmpVar(tt);
        MakeReg(0x4fb, tt, (tagSYM *)ts);
        if (i == 0x60) {
            MakeUnary(LoUnalignedMoveOpcode(tt), tt, pp[0], pp[1], Tuple::InsertBefore, t);
        } else if (i == 0x70) {
            MakeUnary(LoUnalignedMoveOpcode(tt), tt, pp[0], pp[1], Tuple::InsertBefore, t);
        } else {
            MakeUnary(LoMoveOpcode(tt), tt, pp[0], pp[1], Tuple::InsertBefore, t);
        }
    }
    MakeUnary(0x75, g_103fa5e8, label, br, Tuple::InsertBefore, t);
    Tuple *final = LoMakeTmpVarReg(g_103fa608);
    final->field_28 = (int)ts->field_113f4 + 0x89e4;
    Tuple::AppendDst(br, final);
    final->sym->prev = label;
    MakeBranch(0xff, 2, br2, final, label, Tuple::InsertBefore, t);

    if (step) {
        for (int left = step; left > 0; left -= 0x10) {
            MakeIndir(0x4fe, tt, (tagSYM *)ts, left, srcPas ? pp[0] : 0, 0, 0xff, 0);
            MakeIndir(0x4fe, tt, (tagSYM *)ts, left, dstPas ? pp[1] : 0, 0, 0xff, 0);
            SymMakeTmpVar(tt);
            MakeReg(0x4fb, tt, (tagSYM *)ts);
            MakeUnary(LoMoveOpcode(tt), tt, pp[0], pp[1], Tuple::InsertBefore, t);
            MakeUnary(LoMoveOpcode(tt), tt, pp[0], pp[1], Tuple::InsertBefore, t);
        }
    }
    *pFlag = 1;
    Tuple *lbl = Tuple::MakeLabel((tagSYMBOL *)newlabel());
    MakeBranch(0x103, 0, 0, lbl, 0, Tuple::InsertBefore, t);
    Tuple::InsertBefore(br, lbl);
    Tuple::InsertAfter(br, lbl);
    CgiBlockIntrinToCallRemoveExtraSources(t);
    tagSYM *e = libentry((tagSYM *)0, (void *)0x1001b2b8);
    Tuple *ua = MakeUserAddr(e);
    Tuple *call = ChangeToCall(t, 0x18, ua, 0);
    LoLowerCall(call);
    return 0;
}
