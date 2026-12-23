// LoLowerCall (lower.obj): lower a call - argument loading, stack adjust, scratch registers.
#include "fleet/lower_main.h"

Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
tagSYM *__fastcall SymMakeEquiv(tagSYM *dst, tagSYM *src, TupleType type, int a);
unsigned long __fastcall LoMoveOpcode(TupleType a, TupleType b);
void __fastcall ReplaceAndUnlinkDst(Tuple *t, Tuple *a, Tuple *b);
void __fastcall Free(Tuple *t);
int __fastcall LoProcessArgs(Tuple *t);
void __fastcall LoAddCallScratchRegs(Tuple *t);
bool __fastcall EquiVType(TupleType a, TupleType b);
void *__cdecl memset(void *, int, unsigned);
char *__fastcall getmem(unsigned pool, unsigned size);

extern TupleType g_103fa7c4, g_103fa7c8, g_103fa7cc, g_103fa7d4, g_103fa7d8, g_103fa7dc, g_103fa7e0, g_103fa7e4;
extern void *g_1003efe0;
extern int FWvmSafe;

typedef tagSYM *(__fastcall *RegGetSubRegFn)(tagSYM *, int, int, void (__fastcall *)(Tuple *, Tuple *), Tuple *);

void __fastcall InsertBefore(Tuple *where, Tuple *t);
void __fastcall InsertAfter(Tuple *where, Tuple *t);
Tuple *__fastcall AppendSrc(Tuple *instr, Tuple *src);
__declspec(noreturn) void __fastcall assert(const void *file, int line);

// @ 0x100bdc80 open 74% regalloc: frame 0x10 vs 0x1c and different registers (t in esi vs ebx, dst in edi), the type-class switch assigns the same register symbols but through different branches, and InsertBefore/AppendSrc are free declarations here so their mangled names differ from Tuple's members
Tuple *__fastcall LoLowerCall(Tuple *t)
{
    t->opcode = 0x18;
    Tuple *dst = t->dst;
    if (!dst || !((1 << dst->kind) & 6))
        return t;
    TupleType ty = dst->type;
    tagSYM *reg;
    TupleType scratchTy;
    switch (ty.BaseType()) {
    case 1:
    case 2:
        reg = (tagSYM *)(*(char **)(tls_0 + 0x113f4) + 0x64);
        scratchTy = g_103fa7b8;
        break;
    case 5:
        reg = (tagSYM *)(*(char **)(tls_0 + 0x113f4) + 0x7d00);
        scratchTy = g_103fa7d8;
        break;
    case 6:
        reg = (tagSYM *)(*(char **)(tls_0 + 0x113f4) + 0x3840);
        scratchTy = g_103fa7e0;
        break;
    case 0xd:
        if (EquiVType(ty, g_103fa7c8)) {
            reg = (tagSYM *)(*(char **)(tls_0 + 0x113f4) + 0x2bc0);
            scratchTy = g_103fa7c8;
        } else {
            reg = (tagSYM *)(*(char **)(tls_0 + 0x113f4) + 0x3840);
            scratchTy = g_103fa7e0;
        }
        break;
    case 0xc:
        if (EquiVType(ty, g_103fa7c4)) {
            reg = (tagSYM *)(*(char **)(tls_0 + 0x113f4) + 0x2bc0);
            scratchTy = g_103fa7c4;
        } else {
            reg = (tagSYM *)(*(char **)(tls_0 + 0x113f4) + 0x28a0);
            scratchTy = g_103fa7dc;
        }
        break;
    default:
        assert(g_1003efe0, 0x8cc);
        reg = (tagSYM *)(*(char **)(tls_0 + 0x113f4) + 0x28a0);
        scratchTy = g_103fa7dc;
        break;
    }
    Tuple *tmp = LoMakeTmpVarReg(scratchTy);
    tmp->reg = reg;
    unsigned size = ty.bits & 0xfff;
    tagSYM *subreg = ((RegGetSubRegFn)RegGetSubReg)(reg, (int)(size * 8), 0, InsertAfter, t);
    tagSYM *eq = SymMakeEquiv(tmp->sym, subreg, ty, 0);
    Tuple *r = Tuple::Allocate(0x2c, MP_HEAP);
    if (r) {
        r->kind = 1;
        *(void **)r = &g_1002bad4;
    } else {
        r = (Tuple *)getmem(0, 0x2c);
    }
    r->opcode = MapOpcode(0x4fb);
    r->sym = eq;
    r->reg = subreg;
    r->type = ty;
    Tuple *mv = Tuple::MakeUnary(LoMoveOpcode(ty, ty), ty, r, 0, InsertBefore, t);
    ReplaceAndUnlinkDst(t, dst, mv);
    Free(dst);
    t->dst = mv;
    if (t->src->kind == 3)
        LoMdLoadOprToReg(t->src, 0);
    LoProcessArgs(t);
    LoAddCallScratchRegs(t);
    Tuple *free = (Tuple *)(*(char **)(tls_0 + 0x7ac));
    TupleType spareTy = g_103fa7b8;
    tagSYM *spare = (tagSYM *)(*(char **)(tls_0 + 0x113f4) + 0x1f4);
    if (free) {
        *(char **)(tls_0 + 0x7ac) = *(char **)((char *)free + 4);
        memset(free, 0, 0x2c);
    } else {
        free = (Tuple *)getmem(0, 0x2c);
    }
    free->field_e |= 1;
    free->kind = 1;
    *(void **)free = &g_1002bad4;
    free->opcode = 0x4fb;
    free->type = spareTy;
    free->sym = spare;
    free->reg = spare;
    AppendSrc(t, free);
    return t;
}
