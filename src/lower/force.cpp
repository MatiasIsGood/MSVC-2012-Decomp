// Lowering: forcing an operand to a type and bringing a comparison next to its use.
#include "globopt.h"
#include "accessors.h"

CHECKED_READ(kind)

void __fastcall FixIval(TupleType type, int low, int high);
Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
Tuple *__fastcall MakeUnary(unsigned opcode, TupleType type, Tuple *src, void *fn, Tuple *where);
Tuple *__fastcall MakeReg(unsigned opcode, TupleType type, tagSYM *sym);
void __fastcall SymMakeEquiv(tagSYM *dst, tagSYM *src, TupleType type, unsigned, __int64);
Tuple *__fastcall LoConvert(Tuple *t);
unsigned long __fastcall LoMoveOpcode(TupleType type);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *src, Tuple *with);
void __fastcall Unlink(Tuple *t);
void __fastcall InsertBefore(Tuple *where, Tuple *t);

// @ 0x10153fe0 open 79% layout: the original has two conversion tails chosen by a 16-bit type comparison and keeps the stack frame eight-byte aligned; this build chooses the tails in the opposite order and uses a plain frame
Tuple *__fastcall LoForceOprToType(Tuple *base, TupleType type, Tuple *opr)
{
    TupleType old = base->type;
    if ((old.bits & 0xfff) == (type.bits & 0xfff))
        return base;
    if (Read_kind(base) == 7) {
        base->type = type;
        FixIval(type, base->field_28, base->field_2c);
        return base;
    }
    if ((old.bits & 0xfff) < (type.bits & 0xfff)) {
        Tuple *tmp = LoMakeTmpVarReg(old);
        Tuple *unary = MakeUnary(0x13b, type, tmp, (void *)InsertBefore, base);
        SymMakeEquiv(tmp->sym, opr->sym, type, 0, 0);
        Tuple *reg = MakeReg(0x4fb, type, tmp->sym);
        (void)unary;
        return reg;
    }
    Tuple *tmp = LoMakeTmpVarReg(old);
    Tuple *unary = MakeUnary(0x514, type, tmp, (void *)InsertBefore, base);
    return LoConvert(unary);
}

// @ 0x10044f60 open schedule: the original walks both source lists in one pass with a shared insert-move tail; this build has two separate tails and a different order of the kind tests
void __fastcall LoMakeCmpAdjacent(Tuple *t, Tuple *cmp)
{
    if ((void *)t->block == (void *)cmp)
        return;
    if (cmp->opcode != 0x53d)
        return;
    Tuple *s = cmp->src;
    if (!s)
        return;
    if ((1u << s->kind & 6) != 0) {
        Tuple *tmp = LoMakeTmpVarReg(s->type);
        Tuple *mv = MakeUnary((unsigned)LoMoveOpcode(s->type), s->type, tmp, (void *)InsertBefore, cmp);
        ReplaceSrc(cmp, s, mv);
        s = (Tuple *)t->src;
        s = (Tuple *)s->next;
        if ((1u << s->kind & 6) == 0 && s->kind != 6) {
            Tuple *t2 = LoMakeTmpVarReg(s->type);
            Tuple *mv2 = MakeUnary((unsigned)LoMoveOpcode(s->type), s->type, t2, (void *)InsertBefore, cmp);
            ReplaceSrc(cmp, s, mv2);
        }
    } else {
        Tuple *t2 = cmp->src;
        Tuple *s2 = (Tuple *)t2->next;
        if (s2 && (1u << s2->kind & 6) != 0) {
            Tuple *tmp = LoMakeTmpVarReg(s2->type);
            Tuple *mv = MakeUnary((unsigned)LoMoveOpcode(s2->type), s2->type, tmp, (void *)InsertBefore, cmp);
            ReplaceSrc(cmp, s2, mv);
        }
    }
    Unlink(cmp);
    InsertBefore(t, cmp);
}
