// More intrinsic expansions: control-register access, segment limits, and masks.
#include "fleet/decls_s032.h"
#include "accessors.h"

CHECKED_READ(field_22)

extern unsigned g_103fa5bc, g_103fa5d8, g_103fa5dc, g_103fa5e4;
extern __declspec(thread) int tls_dcf4;

// @ 0x1024a350 exact
Tuple *CgiExpandXtest(Tuple *instr, Tuple **args)
{
    if (instr->dst == 0)
        return instr->next;
    Tuple *reg = MakePhysRegTmpReg(*(TupleType *)&g_103fa608);
    Tuple *t = MakeInstrNoSrc(0x4f4, *(TupleType *)&g_103fa608, reg, InsertBefore, instr);
    // The new instruction is recorded on the temporary register's symbol.
    *(void **)((char *)reg->field_24 + 0x18) = t;
    return MakeUnary(0x27b, *(TupleType *)&g_103fa5dc, instr->dst, reg, InsertBefore, instr);
}

// @ 0x1024b290 open other: the compiler keeps different values in registers across the two calls
Tuple *CgiLZPopCnt(unsigned long opcode, Tuple *instr, Tuple **args, TupleType type)
{
    Tuple *leaf = LoForceOprToType(instr, *args, type, *(TupleType *)&g_103fa608);
    Tuple *t = MakeUnary(opcode, *(TupleType *)&g_103fa608, leaf, args[1], InsertBefore, instr);
    AppendDst(t, MakePhysReg(0x161, *(TupleType *)&g_103fa608));
    return t;
}

// @ 0x1024e010 open other: the compiler reuses a register for the physical register number and the tuple
Tuple *CgiReadCR(unsigned long index, Tuple *instr)
{
    Tuple *t = instr->dst;
    if (t == 0 || t->kind == 0xb)
        return instr->next;
    Tuple *reg = MakePhysReg(index, *(TupleType *)&g_103fa5e8);
    t = MakeUnary(0x158, *(TupleType *)&g_103fa5e8, reg, t, InsertBefore, instr);
    if (tls_dcfc == 0 && FWvmSafe == 0)
        AppendSrc(t, MakeSymSet(MscGetSrcPasIndex(instr)));
    return t;
}

// @ 0x1024ec20 exact
Tuple *CgiSegmentLimit(Tuple *instr, Tuple **args)
{
    Tuple *tmp = LoMakeTmpVarReg(args[0]->type);
    MakeUnary(0x13b, tmp->type, tmp, args[0], InsertBefore, instr);
    Tuple *dst = instr->dst;
    TupleType type = instr->type;
    // The destination defaults to the temporary when the instruction has none.
    if (dst == 0)
        dst = tmp;
    Tuple *t = MakeUnary(0x12c, type, dst, tmp, InsertBefore, instr);
    AppendDst(t, MakePhysReg(0x161, *(TupleType *)&g_103fa608));
    return t;
}

// @ 0x102499e0 open 71% other: the compiler computes the constant with sete/and instead of sbb/neg
Tuple *CgiDebugBreak(Tuple *instr)
{
    int x = (Read_field_22(instr) == 0x21f) ? 0 : -1;
    x = ((x & 0x29) + 3);
    Tuple *c = MakeIntConst(*(TupleType *)&g_103fa5c4, x);
    Tuple *t = MakeUnaryNoDst(0xfa, *(TupleType *)&g_103fa5c4, c, InsertBefore, instr);
    AppendDst(t, MakePhysReg(0x161, *(TupleType *)&g_103fa608));
    return t;
}

// @ 0x1024e2f0 open 70% other: the compiler computes the register number with sbb/neg instead of a branch
Tuple *CgiReadFSGSBase(Tuple *instr)
{
    int reg = (Read_field_22(instr) < 0x919) ? 0x470 : 0x46f;
    Tuple *old = instr->dst;
    if (old == 0)
        return instr->next;
    UnlinkDst(instr, old);
    Tuple *p = MakePhysReg(0x49 + (reg != 0x46f), *(TupleType *)&g_103fa5c8);
    return MakeUnary(reg, *(TupleType *)&g_103fa5c8, old, p, InsertBefore, instr);
}

// @ 0x1024ee90 exact
Tuple *CgiSimpleIntrinsicMemoryBarrier(Tuple *instr, TupleType type, unsigned long opcode)
{
    Tuple *t = MakeInstr(opcode, type, InsertBefore, instr);
    if (tls_dcf4 != 0 && FWvmSafe.value == 0) {
        AppendSrc(t, MakeSymSet(1));
        AppendDst(t, MakeSymSet(1));
    }
    return t;
}
