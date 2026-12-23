// RewriteFormal (inline.obj): rewrite one use of a formal parameter in the copied inlinee.
#include "inlcommon.h"

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    unsigned char field_9[3];
    tagSYM *base;                                   // 0x0c
    char field_10[0xc];
    void *field_1c;                                 // 0x1c
    char field_20[0xc];
    unsigned long field_2c;
    char field_30[4];
    Tuple *field_34;                                // 0x34
};

extern TupleType g_103e7a80;
extern int Nerrors;

tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
int __fastcall SymIsAutoish(tagSYM *sym);
void __fastcall SymSetAddrTaken(tagSYM *sym);
void __fastcall MoveExpr(Tuple *t, int where);
Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
void __cdecl fatal(int, const char *, int);

// The definition-hoisting tail, shared by the plain and the address-case paths.
static __forceinline void HoistDef(Tuple *r, Tuple *instr)
{
    if ((1 << r->kind) & 6) {
        Tuple *d = (Tuple *)r->sym->field_1c;
        if (d) {
            Tuple::Unlink(d);
            Tuple::InsertBefore(instr, d);
            MoveExpr(d, 0);
        }
    } else if (r->kind == 6 && r->src && ((1 << r->src->kind) & 6) && (Tuple *)r->src->sym->field_1c) {
        Tuple *d = (Tuple *)r->src->sym->field_1c;
        Tuple::Unlink(d);
        Tuple::InsertBefore(instr, d);
        MoveExpr(d, 0);
    }
}

// @ 0x100b9ac0 open 64% regalloc: reconstructed from the 2005 RewriteFormal (inline.c) with the 2012 names (Tuple::FindMemRef/Unlink/InsertBefore/MoveExpr, SymMakeEquiv, MakeSym/MakeReg/MakeDataAddr/MakeIntConst/MakeFloatConst); mine is 602 bytes vs the original's 471 hot, the prolog saves ebx/esi where the original uses ebx for l and esi for instr, the hoist tail is duplicated, and the destination block's sym-chain loop is not recovered
void __fastcall RewriteFormal(Tuple *instr, Tuple *l, Tuple *(__fastcall *repl)(Tuple *, Tuple *, Tuple *))
{
    tagSYM *base = l->sym->base;
    Tuple *r;
    Tuple *a;
    unsigned ty;

    if (base->field_1c == 0)
        return;
    r = (Tuple *)((Tuple *)base->field_34)->field_2c;
    if (r == 0)
        return;
    if (l->field_1c & 0x80) {
        unsigned k = 1u << (r->kind & 0x1f);
        if (k & 0x18) {
            Tuple *mr = 0;
            Tuple *ref = Tuple::FindMemRef(instr, l, &mr);
            unsigned op = SymIsAutoish(l->sym) ? 0x27a : 0x27b;
            Tuple *nl = Tuple::MakeSym(op, ref->type, SymMakeEquiv(l->sym, ref->type, ref->type.bits & 0xfff, 0));
            (mr != instr->dst ? Tuple::ReplaceSrc : Tuple::ReplaceDst)(instr, ref, nl);
            return;
        }
        if (r->kind == 7) {
            ChangeLeafType(r, l->type);
            repl(instr, l, MakeTmpUnary(0x510, r->type, r, Tuple::InsertBefore, instr)->dst);
            return;
        }
    }
    if (l->kind == 3) {
        tagSYM *eq = SymMakeEquiv(l->sym, l->type, l->type.bits & 0xfff, l->field_28);
        Tuple *da = Tuple::MakeDataAddr(SymIsAutoish(l->sym) ? 0x27a : 0x27b, eq);
        if (((tagSYM *)eq->base)->field_10[0] != 0)
            SymSetAddrTaken(eq);
        else
            eq->field_9[0] |= 2;
        r = da;
    }
    ty = l->type.bits;
    a = r;
    if (r->type.bits == ty) {
        repl(instr, l, r);
        HoistDef(r, instr);
        return;
    }
    int hoisted = 0;
    switch (r->kind) {
    case 1:
    case 2: {
        tagSYM *eq = SymMakeEquiv(l->sym, l->type, ty & 0xfff, l->field_28);
        if (r->kind == 2)
            a = Tuple::MakeSym(r->opcode, l->type, eq);
        else
            a = Tuple::MakeReg(0x4fb, l->type, eq, (tagSYM *)eq->base);
        break;
    }
    case 3:
    case 4:
        a = repl(instr, l, r);
        a->type.bits = ty;
        hoisted = 1;
        break;
    case 6:
        r->type.bits = ty;
        a = r;
        break;
    case 7:
        a = Tuple::MakeIntConst(l->type, *(int *)&r->field_28);
        break;
    case 8:
        a = Tuple::MakeFloatConst(l->type, &r->sym);
        break;
    default:
        Nerrors++;
        fatal(1, 0, 0x18c5);
        break;
    }
    if (!hoisted)
        repl(instr, l, a);
    HoistDef(r, instr);
}



