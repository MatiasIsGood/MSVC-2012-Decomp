// @ 0x10150ff0 open 71% partial: the main line comes from the 2005 reference and the 2012 listing
// (LoMakeTmpVarReg(t->type), MakeBinary with the operation taken from pp[2]->field_28,
// then the 0x2000-type / 0x52e-opcode path with MapOpcode(0x163), LoLowerTuple,
// MakePhysRegTmpReg, AppendDst/AppendSrc, MakeIntConst and MakeUnary); the exact argument
// positions of the 2012 helpers are not reproduced.
#include "tuple.h"

Tuple *LoMakeTmpVarReg(TupleType);
Tuple *MakeBinary(unsigned, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
Tuple *MakeUnary(unsigned, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
Tuple *MakeIntConst(TupleType, __int64);
int MapOpcode(unsigned);
Tuple *LoLowerTuple(Tuple *);
Tuple *MakePhysRegTmpReg(unsigned);
Tuple *AppendDst(Tuple *, Tuple *);
Tuple *AppendSrc(Tuple *, Tuple *);
void InsertBefore(Tuple *, Tuple *);
extern unsigned g_103fa608;

Tuple *CgiOverflowCheck(Tuple *t, Tuple **const pp)
{
    TupleType ty = t->type;
    Tuple *tmp = LoMakeTmpVarReg(ty);
    Tuple *n = MakeBinary(pp[2]->field_28, tmp, pp[0], pp[1], InsertBefore, t);
    if ((ty.bits & 0x1f000) == 0x2000 && n->opcode == 0x52e) {
        n->opcode = MapOpcode(0x163);
        Tuple *lowered = LoLowerTuple(n);
        Tuple *phys = MakePhysRegTmpReg(g_103fa608);
        AppendDst(lowered, phys);
        Tuple *q = LoMakeTmpVarReg(ty);
        Tuple *k = MakeIntConst(ty, -1);
        Tuple *u = MakeUnary(0x13b, ty, q, k, InsertBefore, t);
        Tuple *b = MakeBinary(0x22 + (lowered->opcode == 3 ? 2 : 0), q, u->dst, phys, InsertBefore, t);
        AppendSrc(b, q);
        Tuple *m = MakeUnary(0x13b, ty, b->dst, b, InsertBefore, t);
        return m;
    }
    return n;
}
