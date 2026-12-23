// @ 0x1017dfb0 open 81%
// PtInlAssertExpr from ptinl.obj: build the assertion "lhs cc rhs" at a block head - an
// assignment when cc is "==", otherwise a guarded compare that traps on the false case.
// Shape per the 2005 reference source (MSVC-2005-Decomp c2/ptinl.c) and this binary's calls.
// partial: the general path's tuple wiring is a first approximation.
#include "tuple.h"

struct tagBLOCK;
struct tagSYMBLKIND { char field_0[8]; unsigned char kind; };

Tuple *__fastcall MakeBlock();
Tuple *__fastcall MakeExcept(unsigned long, TupleType);
Tuple *__fastcall MakeTmpCompare(TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeTmpQuestion(unsigned char, TupleType, Tuple *, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
extern TupleType g_103ea4a0;

Tuple *__fastcall PtInlAssertExpr(Tuple *lhs, Tuple *rhs, unsigned char cc, tagBLOCK *blk)
{
    if (cc == 1) {
        tagSYMBLKIND *s = (tagSYMBLKIND *)lhs->sym;
        if (s->kind == 3 || s->kind == 4 || s->kind == 5 || s->kind == 6)
            return Tuple::MakeUnary(0x510, lhs->type, lhs, rhs, 0, 0);
    }
    Tuple *endt = MakeBlock();
    Tuple *guard = MakeExcept(0x58e, lhs->type);
    Tuple::InsertBefore((Tuple *)blk, guard);
    endt->next = guard;
    guard->prev = endt;
    Tuple *cmp = MakeTmpCompare(lhs->type, lhs, rhs, (void (__fastcall *)(Tuple *, Tuple *))Tuple::InsertBefore, guard);
    Tuple *zero = Tuple::MakeIntConst(g_103ea4a0, 0);
    Tuple *one = Tuple::MakeIntConst(g_103ea4a0, 1);
    Tuple *q = MakeTmpQuestion(cc, g_103ea4a0, cmp->dst, one, zero, (void (__fastcall *)(Tuple *, Tuple *))Tuple::InsertAfter, cmp);
    Tuple *br = MakeExcept(0x58d, g_103ea4a0);
    Tuple::AppendSrc(br, q->dst);
    br->condSetterList = endt;
    return br;
}
