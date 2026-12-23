// MSIL opcodes that produce a new tuple from operand tuples.
#include "fleet/tuple_s026.h"

// @ 0x10200760 open other: the type test for TypedReference is not fully reconstructed
Tuple * __fastcall MSILRefAnyVal(Tuple *first, Tuple *second, Tuple *where)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, second->type, second, &Tuple::InsertBefore, u1);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, u2->dst, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101fc860 open other: the block-copy size expression is not fully reconstructed
Tuple * __fastcall MSILCpblk(Tuple *first, Tuple *second, unsigned char *pdata, int *psize)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, first);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, second->type, second, &Tuple::InsertBefore, u1);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, u2->dst, 0, 0, 0, &Tuple::InsertBefore, first);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}
