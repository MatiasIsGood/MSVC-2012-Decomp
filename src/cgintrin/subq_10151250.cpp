// @ 0x10151250 open 18% other: only the hot entry path is reconstructed (dst checks, MakeInstr from IntrinOpcodeMap, attribute branches, src/dst appends, the SzoRetypeLeaf block); the 2012 signature is (Tuple *t, int op, Tuple **const args), very different from the 2005 single-argument form, and the 1742-byte cold area with the MMX special cases is not attempted.
// cgintrin.obj: expand one MMX/SSE intrinsic tuple into ordinary instructions.
// build: /O2
#include "tuple.h"

struct tagSYM;

struct IntrinInfo {
    int field_0;
    unsigned opcode;          // 0x04
    unsigned flags;           // 0x08
};

extern IntrinInfo IntrinOpcodeMap[];
extern int g_102faf5c[];
extern int g_102faf60[];

Tuple *__fastcall CgiMMPickBaseType(Tuple **out, Tuple *t);
Tuple *__fastcall MakeInstr(unsigned op, void (__fastcall *insert)(Tuple *, Tuple *), TupleType type, Tuple *t);
Tuple *__fastcall MakeUnary(unsigned op, TupleType type, Tuple *a, Tuple *b, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
Tuple *__fastcall MakeBinary(unsigned op, TupleType type, Tuple *a, Tuple *b, Tuple *c, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *d);
Tuple *__fastcall MakeTmpInstrNoSrc(unsigned op, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *t);
Tuple *__fastcall MakeTmpUnary(unsigned op, TupleType type, Tuple *a, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *b);
Tuple *__fastcall MakeIntConst(TupleType type, int value);
Tuple *__fastcall MakeTmpReg(TupleType type);
Tuple *__fastcall MakeSym(unsigned op, TupleType type, tagSYM *sym);
Tuple *__fastcall MakeDataAddr(unsigned op, tagSYM *sym);
Tuple *__fastcall MakeExcept(unsigned op, TupleType type);
Tuple *__fastcall Copy(Tuple *t, int pool);
Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
Tuple *__fastcall LoMoveOpcode(Tuple *t, Tuple *u);
void __fastcall Init(TupleType *type, int a, int b);
void __fastcall PrependSrc(Tuple *t, Tuple *src);
Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
void __fastcall AppendDst(Tuple *t, Tuple *dst);
void __fastcall ReplaceSrc(Tuple *t, Tuple *src);
void __fastcall ReplaceDst(Tuple *t, Tuple *dst);
void __fastcall UnlinkSrc(Tuple *t, Tuple *src);
void __fastcall InsertBefore(Tuple *where, Tuple *t);
void __fastcall InsertAfter(Tuple *where, Tuple *t);
void __fastcall InsertAfterLeaf(Tuple *where, Tuple *leaf);
void __fastcall InsertSrc1(Tuple *t, Tuple *src);
void __fastcall InsertSrc2(Tuple *t, Tuple *src);
Tuple *__fastcall UseLeaf(Tuple *t);
void __fastcall ChangeLeafType(Tuple *t, TupleType type);
void __fastcall CgiMMCombineArgs(Tuple *instr, Tuple *t, int op);
void __fastcall CgiMMIntrinShuffle(Tuple *t, Tuple *instr, int flag);
void __fastcall CgiMMIntrinHandleIndirs(Tuple *t, Tuple *instr, Tuple **args);
void __fastcall CgiMMIntrinExtraWorkNeeded(Tuple *t, Tuple *instr, Tuple **args);
void __fastcall CgiMMReplicateArg(Tuple *t, Tuple *instr);
void __fastcall CgiMMIntrinFMA3Reorder(Tuple *t);
void __fastcall CgiUpdateScalarTuple(Tuple *t, int flag);
void __fastcall SzoRetypeLeaf(Tuple *t, TupleType type);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
Tuple *__fastcall MapOpcode(unsigned op);
int __fastcall CmpLeafs(Tuple *a, Tuple *b);
void __fastcall assert(const char *, int);

extern char g_1001b240[];
extern tagSYM *g_103fa608;
extern TupleType g_103fa5bc, g_103fa5c4, g_103fa5e4;

Tuple *__fastcall CgiExpandMMIntrin(Tuple *t, int op, Tuple **const args)
{
    unsigned in = t->intrinNum;
    Tuple *dst = t->dst;
    Tuple *instr;
    TupleType type;
    int attrs;

    if (dst && dst->kind != 0xb && dst->kind != 1) {
        tagSYM *sym = *(tagSYM **)((char *)dst + 0x10);
        if (sym != g_103fa608) {
            Tuple *r = LoMakeTmpVarReg(*(TupleType *)&sym);
            Tuple *mv = LoMoveOpcode(*(Tuple **)((char *)dst + 0x10), (Tuple *)&r);
            Tuple *u = MakeUnary(0x112, *(TupleType *)&r, mv, dst, InsertAfter, t);
            ReplaceDst(t, u);
        }
        return t;
    }
    CgiMMPickBaseType((Tuple **)&type, t);
    instr = MakeInstr(IntrinOpcodeMap[in].opcode, InsertBefore, type, t);
    attrs = g_102faf5c[in];
    if (attrs & 0x200) {
        CgiMMCombineArgs(instr, t, op);
        return instr;
    }
    if (attrs & 0x80000) {
        CgiMMReplicateArg(t, instr);
        return instr;
    }
    for (Tuple *d = t->dst; d; d = d->next)
        AppendDst(instr, d);
    for (int i = op - 1; i >= 0; i--)
        PrependSrc(instr, args[i]);
    if ((unsigned)(in - 0xbf4) <= 0xe) {
        TupleType ty;
        Init(&ty, (int)((unsigned)instr->type.bits >> 12) & 0x1f, 0x10);
        Tuple *reg = LoMakeTmpVarReg(ty);
        Tuple *mv = LoMoveOpcode(instr, (Tuple *)&reg);
        Tuple *u = MakeUnary(0x13b, ty, mv, reg, InsertBefore, instr);
        ReplaceSrc(instr, (Tuple *)&u);
        if (in != 0x2b6 && in != 0x1ee)
            SzoRetypeLeaf(instr->src, ty);
        return instr;
    }
    if (instr->opcode == 0x2b7 || instr->opcode == 0x2b6)
        return instr;
    CgiMMIntrinShuffle(t, instr, 0);
    CgiMMIntrinHandleIndirs(t, instr, args);
    attrs = g_102faf5c[in];
    if ((attrs & 0x4000) == 0) {
        if (attrs & 0x800) {
            attrs |= 0x8000;
        } else if (!(attrs & 0x8000)) {
            if (!(attrs & 0x20000))
                CgiMMIntrinExtraWorkNeeded(t, instr, args);
        }
    }
    if ((attrs & 8) == 0 && (attrs & 0x10) == 0 && (attrs & 0x100000) == 0 && (attrs & 0x400000) == 0) {
        CgiMMIntrinShuffle(t, instr, 1);
        if (!instr->dst)
            return (Tuple *)0;
    }
    return instr;
}
