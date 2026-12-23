// cgintrin.obj intrinsics: each is lowered to a short sequence of tuples. The ones that only return dst are stubs.
#include "expand_other.h"

// @ 0x1024dad0 forced conv ?MakeMultiSrc@Tuple@@SIPAV1@KVTupleType@@PAV1@1111P6IX11@Z1@Z dead=5,6,7
Tuple *CgiOutP(Tuple *instr, Tuple **args)
{
    Tuple *t;
    Tuple *dst = instr->dst;
    if (dst && dst->kind != 0xb) {
        TupleType type = instr->type;
        if (TupleType::EquivType(TupleType(type), g_103fa5ec))
            type = g_103fa5e0;
        Tuple *result = LoMakeTmpVarReg(type);
        ThreadState *state = (ThreadState *)tls_8;
        result->reg = RegGetSubReg(state->registers + 1, type.Size() * 8, 0);
        t = Tuple::MakeBinary(0x170, type, result, LoForceOprToType(args[0], g_103fa5e0, instr), args[1],
                              Tuple::InsertBefore, instr);
        if (!HasSymbol(dst))
            dst = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(0x13b, type, dst, result, Tuple::InsertBefore, instr);
    } else {
        t = Tuple::MakeMultiSrc(0x170, args[1]->type, LoForceOprToType(args[0], g_103fa5e0, instr), args[1], 0, 0, 0,
                                Tuple::InsertBefore, instr);
    }
    if (tls_dcf4 && !FWvmSafe.value) {
        Tuple::AppendSrc(t, Tuple::MakeSymSet(MscGetSrcPasIndex(instr)));
        Tuple::AppendDst(t, Tuple::MakeSymSet(MscGetDstPasIndex(instr)));
    }
    return t;
}

// @ 0x10249cc0 forced reg t409 ecx
Tuple *CgiExpandLWPINS(Tuple *instr, Tuple **args)
{
    Tuple *dst = instr->dst;
    Tuple *first = Tuple::MakeTmpUnary(0x13b, args[0]->type, args[0], Tuple::InsertBefore, instr);
    Tuple *second = Tuple::MakeTmpUnary(0x13b, g_103fa5e4, args[1], Tuple::InsertBefore, instr);
    Tuple *t = Tuple::MakeUnaryNoDst(0x46e, g_103fa5ec, Read_dst(first), Tuple::InsertBefore, instr);
    Tuple::AppendSrc(t, Read_dst(second));
    Tuple::AppendSrc(t, args[2]);
    Tuple::AppendSrc(t, Tuple::MakeSymSet(1));
    Tuple *flags = Tuple::MakeTmpReg(g_103fa608);
    Read_sym(flags)->def = t;
    ThreadState *state = (ThreadState *)tls_8;
    __assume(state != 0);
    flags->reg = state->registers + 0x161;
    Tuple::AppendDst(t, flags);
    Tuple::AppendDst(t, Tuple::MakeSymSet(1));
    Tuple *result;
    if (dst && !IsKind(dst, 0xb)) {
        Tuple *low = Tuple::MakeReg(0x4fb, g_103fa5dc, SymMakeEquiv(Read_sym(Read_dst(instr)), g_103fa5dc, 4, 0), 0);
        result = Tuple::MakeUnary(0x278, g_103fa5dc, low, flags, Tuple::InsertBefore, instr);
    } else {
        result = Tuple::MakeExcept(0x577, instr->type);
        Tuple::AppendSrc(result, flags);
        Tuple::InsertAfter(t, result);
    }
    return result;
}

// @ 0x1024e660 forced frame align on
Tuple *CgiReadTSC(Tuple *instr)
{
    if (!Read_dst(instr))
        return instr->next;
    Tuple *low = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *eax = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(low->sym, g_103fa5e4, 4, 0), 0);
    Tuple *high = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *edx = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(high->sym, g_103fa5e4, 4, 0), 0);
    low->reg = tls_113f4 + 1;
    eax->reg = tls_113f4 + 17;
    high->reg = tls_113f4 + 3;
    edx->reg = tls_113f4 + 19;
    Tuple *t = Tuple::MakeInstrNoSrc(0x207, g_103fa5e4, eax, Tuple::InsertBefore, instr);
    Tuple::AppendDst(t, edx);
    Tuple::MakeBinary(0x288, g_103fa5e8, high, high, Tuple::MakeIntConst(g_103fa5dc, 0x20), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x16d, g_103fa5e8, low, low, high, Tuple::InsertBefore, instr);
    Tuple::MakeUnary(0x13b, g_103fa5e8, instr->dst, low, Tuple::InsertBefore, instr);
    return t;
}

// @ 0x1024f950 forced conv ?MakePhysRegTmpReg@Tuple@@SIPAV1@KVTupleType@@@Z dead=0; reg t376 eax; reg t380 eax
Tuple *CgiVmInstrGenerateDst(Tuple *instr, Tuple *vm)
{
    ThreadState *state = (ThreadState *)tls_8;
    __assume(state != 0);
    if (state->field_dcec && !FWvmSafe.value) {
        Tuple::AppendSrc(vm, Tuple::MakeSymSet(1));
        Tuple::AppendDst(vm, Tuple::MakeSymSet(1));
    }
    if (instr->dst && HasSymbol(instr->dst)) {
        Tuple *flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
        Tuple::AppendDst(vm, flags);
        flags->sym->def = vm;
        Tuple *carry = LoMakeTmpVarReg(g_103fa5dc);
        Tuple *setCarry = Tuple::MakeUnary(0x27a, g_103fa5dc, carry, flags, Tuple::InsertAfter, vm);
        flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
        Tuple::AppendDst(setCarry, flags);
        flags->sym->def = setCarry;
        Tuple *zero = LoMakeTmpVarReg(g_103fa5dc);
        Tuple *setZero = Tuple::MakeUnary(0x278, g_103fa5dc, zero, flags, Tuple::InsertAfter, setCarry);
        flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
        Tuple::AppendDst(setZero, flags);
        flags->sym->def = setZero;
        Tuple *sum = Tuple::MakeBinary(2, g_103fa5dc, carry, carry, zero, Tuple::InsertAfter, setZero);
        Tuple::AppendSrc(sum, flags);
        Tuple::MakeUnary(0x13b, g_103fa5dc, Read_dst(instr), carry, Tuple::InsertAfter, sum);
        return vm;
    }
    Tuple::AppendDst(vm, Tuple::MakePhysReg(0x161, g_103fa608));
    return vm;
}

// @ 0x1024a6f0 forced frame align on
Tuple *CgiFixVPROTI(Tuple *instr, Tuple **args)
{
    if (IsKind(args[1], 7))
        return CgiExpandMMIntrin(instr, 2, args);
    Tuple *value = Tuple::MakeTmpUnary(0x142, g_103fa5d4, args[0], Tuple::InsertBefore, instr);
    Tuple *count = LoMakeTmpVarReg(g_103fa5e4);
    Tuple::MakeUnary(0x160, g_103fa5c4, count, LoForceOprToType(args[1], g_103fa5cc, instr), Tuple::InsertBefore, instr);
    unsigned long opcode;
    int repeat;   // spreads the count over all elements
    int shuffle;
    switch (instr->intrinNum) {
    case 0x8f5:
        opcode = 0x44c;
        repeat = 0x1010101;
        shuffle = 0;
        break;
    case 0x8f6:
        opcode = 0x44d;
        repeat = 0x10001;
        shuffle = 0;
        break;
    case 0x8f7:
        opcode = 0x44e;
        repeat = 0;
        shuffle = 0;
        break;
    default:
        opcode = 0x44f;
        repeat = 0;
        shuffle = 0x44;
        break;
    }
    Tuple *spread = LoMakeTmpVarReg(g_103fa5e4);
    if (repeat)
        Tuple::MakeBinary(0xf5, g_103fa5c4, spread, count, Tuple::MakeIntConst(g_103fa5e4, repeat), Tuple::InsertBefore,
                          instr);
    else
        spread = count;
    Tuple *vector = Tuple::MakeTmpUnary(0x13e, g_103fa5d4, spread, Tuple::InsertBefore, instr);
    Tuple *counts = Tuple::MakeTmpBinary(0x1de, g_103fa5d4, vector->dst, Tuple::MakeIntConst(g_103fa5dc, shuffle),
                                         Tuple::InsertBefore, instr);
    return Tuple::MakeBinary(opcode, g_103fa5d4, instr->dst, value->dst, counts->dst, Tuple::InsertBefore, instr);
}

// @ 0x1024f5e0 forced frame align on
Tuple *CgiVaArg(Tuple *instr, Tuple **args)
{
    Tuple *list;    // the va_list, or its address
    Tuple *current;
    TupleType type = g_103fa5bc;
    if (args[0]->kind == 3) {
        tagSYM *sym = SymMakeEquiv(Read_sym(args[0]), type, 8, 0);
        list = Tuple::MakeSym(SymExtractOpcode[sym->storage], g_103fa5bc, sym);
        current = list;
    } else {
        list = Read_dst(Tuple::MakeUnary(LoMOVorLEA(args[0]), g_103fa5bc, Tuple::MakeTmpVar(type), args[0],
                                         Tuple::InsertBefore, instr));
        Tuple *memory = Tuple::MakeIndir(0x4fe, g_103fa5bc, 0, 0, list, 0, 1, 0xff);
        current = Read_dst(Tuple::MakeUnary(0x13b, g_103fa5bc, Tuple::MakeTmpVar(g_103fa5bc), memory,
                                            Tuple::InsertBefore, instr));
    }
    int size = (int)args[1]->value;
    if (size > 8 || (size & (size - 1)))    // passed by address
        current = Read_dst(Tuple::MakeUnary(0x13b, g_103fa5bc, Tuple::MakeTmpVar(g_103fa5bc),
                                            Tuple::MakeIndir(0x4fe, g_103fa5bc, 0, 0, current, 0, 1, 0xff),
                                            Tuple::InsertBefore, instr));
    Tuple *dst = instr->dst;
    if (dst && dst->kind != 0xb)
        Tuple::MakeUnary(0x13b, g_103fa5bc, dst, current, Tuple::InsertBefore, instr);
    if (IsKind(args[0], 3))
        return Tuple::MakeBinary(3, g_103fa5bc, list, list, Tuple::MakeIntConst(g_103fa5bc, 8), Tuple::InsertBefore,
                                 instr);
    list = Tuple::MakeIndir(0x4fe, g_103fa5bc, 0, 0, list, 0, 1, 0xff);
    return Tuple::MakeBinary(3, g_103fa5bc, list, list, Tuple::MakeIntConst(g_103fa5bc, 8), Tuple::InsertBefore, instr);
}

// @ 0x1024c400 open 96% other: with `frame align pad; reg _low$1 ecx; reg _leaf$1 ecx` only the null test of the symbol set found by DestinationPas is missing
Tuple *CgiMULX(Tuple *instr, Tuple **args)
{
    TupleType type = instr->type;
    Tuple *low = instr->dst;
    Tuple *first = args[0];
    Tuple *second = args[1];
    Tuple *highResult = args[2];
    Tuple *t = Tuple::MakeUnaryNoDst(0x4e1, type, first, Tuple::InsertBefore, instr);
    if (!low || low->kind == 0xb)
        low = 0;
    if (highResult->kind == 7 && !highResult->valueLow && !highResult->valueHigh && !low) {
        t->opcode = MapOpcode(0x4f6);
        return t;
    }
    unsigned long reg = type.bits == g_103fa5e4.bits ? 0x13 : 3;    // EDX or RDX
    Tuple *implicit = Tuple::MakePhysRegTmpVar(reg, type);
    Tuple::MakeUnary(0x13b, type, implicit, second, Tuple::InsertBefore, t);
    Tuple::AppendSrc(t, implicit);
    Tuple *high = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
    if (IsZero(highResult)) {
        Tuple *use = Tuple::MakeExcept(0x577, type);
        Tuple::AppendSrc(use, high);
        Tuple::InsertBefore(instr, use);
    } else {
        if (highResult->kind != 5 && highResult->kind != 3) {
            highResult = Tuple::MakeIndir(0x4fe, type, 0, 0, highResult, 0, DestinationPas(instr), 0xff);
        } else {
            Tuple::ChangeToExtract(highResult);
            highResult->type = type;
            if (highResult->kind == 2 && !((TupleType *)highResult->sym)->IsCompatibleWith(type))
                highResult->sym = SymMakeEquiv(highResult->sym, type, type.Size(), 0);
        }
        Tuple::MakeUnary(0x13b, type, highResult, high, Tuple::InsertBefore, instr);
    }
    Tuple::AppendDst(t, high);
    if (!low) {
        low = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
        Tuple *use = Tuple::MakeExcept(0x577, type);
        Tuple::AppendSrc(use, low);
        Tuple::InsertBefore(instr, use);
    }
    Tuple::AppendDst(t, low);
    return t;
}

// @ 0x1024c160 open other: 591-byte expansion with stack arguments; frame layout differs
void __fastcall CgiMMCombineArgsUsingScalarStore(Tuple *a, Tuple *b, int n, Tuple ** const args)
{
}

// @ 0x1024a3c0 forced frame align on
Tuple *CgiExtractQuadImmediate(Tuple *instr, Tuple **args)
{
    if (IsKind(args[1], 7) && IsKind(args[2], 7))
        return CgiExpandMMIntrin(instr, 3, args);
    Tuple *dst = instr->dst;
    TupleType type = dst->type;
    Tuple *value = LoMakeTmpVarReg(g_103fa5d4);
    Tuple::MakeUnary(0x142, g_103fa5d4, value, args[0], Tuple::InsertBefore, instr);
    Tuple *field = LoMakeTmpVarReg(g_103fa5d4);
    Tuple *length = LoMakeTmpVarReg(g_103fa5e4);
    Tuple *index = LoMakeTmpVarReg(g_103fa5e4);
    Tuple *control = LoMakeTmpVarReg(g_103fa5e4);
    Tuple::MakeUnary(0x160, g_103fa5e4, length, LoForceOprToType(args[2], g_103fa5dc, instr), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0xa, g_103fa5e4, length, length, Tuple::MakeIntConst(g_103fa5e4, 0x3f), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x288, g_103fa5e4, control, length, Tuple::MakeIntConst(g_103fa5dc, 8), Tuple::InsertBefore, instr);
    Tuple::MakeUnary(0x160, g_103fa5e4, index, LoForceOprToType(args[1], g_103fa5dc, instr), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0xa, g_103fa5e4, index, index, Tuple::MakeIntConst(g_103fa5e4, 0x3f), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x16d, g_103fa5e4, control, control, index, Tuple::InsertBefore, instr);
    Tuple::MakeUnary(0x13e, g_103fa5d4, field, control, Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x2bd, g_103fa5d4, value, value, field, Tuple::InsertBefore, instr);
    return Tuple::MakeUnary(0x142, type, dst, value, Tuple::InsertBefore, instr);
}

// @ 0x1024f2a0 open 90% regalloc: the original keeps three copies of the size (ebx, edi, ecx) and spills the symbol in the kind == 3 branch; the build has one, in edi
Tuple *CgiUMul128(Tuple *instr, Tuple **const args)
{
    unsigned long opcode = 0xf4;
    switch (instr->intrinNum - 0x5f4) {     // the original subtracts, then tests
    case 0:
        opcode = 0x163;
        break;
    }
    Tuple *dst;
    if (tls_dcf4 && !FWvmSafe.value) {
        dst = instr->dst;
        if (IsKind(dst, 0xb))
            dst = 0;
    } else {
        dst = instr->dst;
    }
    TupleType type = instr->type;
    Tuple *first = Read_dst(Tuple::MakeTmpUnary(0x13b, type, args[0], Tuple::InsertBefore, instr));
    Tuple *second = Read_dst(Tuple::MakeTmpUnary(0x13b, type, args[1], Tuple::InsertBefore, instr));
    Tuple *highResult = args[2];
    Tuple *low = LoMakeTmpVarReg(type);
    Tuple *high = LoMakeTmpVarReg(type);
    low->reg = tls_113f4 + 1;
    high->reg = tls_113f4 + 3;
    Tuple *t = Tuple::MakeInstr(opcode, type, Tuple::InsertBefore, instr);
    Tuple::AppendDst(t, low);
    Tuple::AppendDst(t, high);
    Tuple::AppendSrc(t, first);
    Tuple::AppendSrc(t, second);
    if (highResult->kind == 3) {
        tagSYM *sym = highResult->sym;
        Tuple::MakeUnary(0x13b, type,
                         Tuple::MakeSym(SymExtractOpcode[sym->storage], type,
                                        SymMakeEquiv(sym->root, type, SizeOf(type), sym->offset)),
                         Tuple::MakeReg(0x4fb, type, SymMakeEquiv(Read_sym(high), type, SizeOf(type), 0),
                                        RegGetSubReg(Read_reg(high), SizeOf(type) * 8, 0)),
                          Tuple::InsertBefore, instr);
    } else {
        unsigned pas = tls_dcf4 && !FWvmSafe.value ? MscGetDstPasIndex(instr) : 1;
        Tuple *address = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(0x13b, type, address, highResult, Tuple::InsertBefore, instr);
        Tuple::MakeUnary(0x13b, type, Tuple::MakeIndir(0x4fe, g_103fa5e8, 0, 0, address, 0, pas, 0xff), high,
                         Tuple::InsertBefore, instr);
    }
    if (dst)
        return LoAssignResult(instr->dst, low, instr);
    return instr->next;
}

// @ 0x10248fb0 open other: 747-byte expansion; requires the original's instruction selection
Tuple *__fastcall CgiBEXTR(Tuple *ctx, Tuple **args)
{
    return ctx->dst;
}

// 0x1024c630 ?CgiMakeAlignedStringInstrConstCount@@YIPAVTuple@@KVTupleType@@PAV1@1_J1II@Z: old-style const
// mangling; not marked.
Tuple *__fastcall CgiMakeAlignedStringInstrConstCount(TupleType ty, Tuple *a, Tuple *b, __int64 n, Tuple *c, unsigned x, unsigned y)
{
    return a;
}

// 0x1024b9f0 ?CgiLockOp@@YIPAVTuple@@KKPAV1@PAPAV1@HH@Z: old-style const mangling; not marked.
Tuple *__fastcall CgiLockOp(unsigned a, unsigned b, Tuple *ctx, Tuple **args, int x, int y)
{
    return ctx->dst;
}

// @ 0x1024b630 open other: 955-byte expansion; requires the original's register allocation
Tuple *__fastcall CgiLockCmpXchg128(Tuple *ctx, Tuple **args, int n)
{
    return ctx->dst;
}

// @ 0x1024bd80 open other: 992-byte expansion with stack arguments; frame layout differs
void __fastcall CgiMMCombineArgsUsingInsert(Tuple *a, Tuple *b, int n, Tuple ** const args)
{
}

// @ 0x1024ca20 open other: 1092-byte expansion; requires the original's temporaries and scheduling
Tuple *__fastcall CgiMathInlineFloorCeil(Tuple *ctx, Tuple ** const args)
{
    return ctx->dst;
}

// @ 0x1024ce70 open other: 1912-byte loop unroller; requires the original's control-flow layout
Tuple *__fastcall CgiMemcmpLoopUnroll2(Tuple *ctx, Tuple **args, int a, int b, int c, Tuple *d, Tuple *e)
{
    return ctx->dst;
}

// @ 0x102501e0 open other: 1843-byte expansion; requires the original's temporaries and scheduling
Tuple *__fastcall CgiXIntrin(Tuple *ctx, Tuple ** const args)
{
    return ctx->dst;
}

struct cgintrin_data_init {
    cgintrin_data_init();
};

// @ 0x10240e50 open other: 32 KB static data initializer; not attempted
cgintrin_data_init::cgintrin_data_init()
{
}

// @ 0x1024e450 forced frame align on
Tuple *CgiReadInternalReg(Tuple *instr, unsigned long opcode, Tuple **args)
{
    if (!Read_dst(instr))
        return instr->next;
    Tuple *number = LoMakeTmpVarReg(g_103fa5e4);
    number->reg = tls_113f4 + 18;
    Tuple::MakeUnary(0x13b, g_103fa5e4, number, LoForceOprToType(args[0], g_103fa5e4, instr), Tuple::InsertBefore, instr);
    Tuple *low = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *eax = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(low->sym, g_103fa5e4, 4, 0), 0);
    Tuple *high = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *edx = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(high->sym, g_103fa5e4, 4, 0), 0);
    low->reg = tls_113f4 + 1;
    eax->reg = tls_113f4 + 17;
    high->reg = tls_113f4 + 3;
    edx->reg = tls_113f4 + 19;
    Tuple *t = Tuple::MakeUnary(opcode, g_103fa5e4, eax, number, Tuple::InsertBefore, instr);
    Tuple::AppendDst(t, edx);
    Tuple::MakeBinary(0x288, g_103fa5e8, high, high, Tuple::MakeIntConst(g_103fa5dc, 0x20), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x16d, g_103fa5e8, low, low, high, Tuple::InsertBefore, instr);
    Tuple::MakeUnary(0x13b, g_103fa5e8, instr->dst, low, Tuple::InsertBefore, instr);
    return t;
}

// @ 0x1024dd10 exact
Tuple *CgiRdWrXMSR(Tuple *instr, unsigned long opcode, Tuple **args)
{
    Tuple *result;
    if (opcode == 0x2b0) {
        Tuple *low = LoMakeTmpVarReg(g_103fa5e8);
        low->reg = tls_113f4 + 1;
        Tuple *high = LoMakeTmpVarReg(g_103fa5e8);
        high->reg = tls_113f4 + 3;
        Tuple *number = LoMakeTmpVarReg(g_103fa5e4);
        number->reg = tls_113f4 + 18;
        Tuple::MakeUnary(0x13b, g_103fa5e4, number, args[0], Tuple::InsertBefore, instr);
        Tuple::MakeUnary(0x13b, g_103fa5e8, high, args[1], Tuple::InsertBefore, instr);
        Tuple::MakeUnary(0x13b, g_103fa5e8, low, args[2], Tuple::InsertBefore, instr);
        result = Tuple::MakeInstr(0x2b1, g_103fa5e4, Tuple::InsertBefore, instr);
        Tuple::AppendSrc(result, number);
        Tuple::AppendSrc(result, low);
        Tuple::AppendSrc(result, high);
        CgiTransferDestinationPAS(result, instr);
    } else {
        Tuple *number = LoMakeTmpVarReg(g_103fa5e4);
        number->reg = tls_113f4 + 18;
        Tuple::MakeUnary(0x13b, g_103fa5e4, number, args[0], Tuple::InsertBefore, instr);
        Tuple *low = LoMakeTmpVarReg(g_103fa5e8);
        low->reg = tls_113f4 + 1;
        Tuple *high = LoMakeTmpVarReg(g_103fa5e8);
        high->reg = tls_113f4 + 3;
        Tuple *t = Tuple::MakeInstr(0x205, g_103fa5e4, Tuple::InsertBefore, instr);
        Tuple::AppendDst(t, low);
        Tuple::AppendDst(t, high);
        Tuple::AppendSrc(t, number);
        CgiTransferSourcePAS(t, instr);
        unsigned pas = PasOfSymSet(Read_dst(instr)->next);
        Tuple *memory = Tuple::MakeIndir(0x4fe, g_103fa5e8, 0, 0, args[1], 0, pas, 0xff);
        Tuple::MakeUnary(0x13b, g_103fa5e8, memory, high, Tuple::InsertBefore, instr);
        result = Tuple::MakeUnary(0x13b, g_103fa5e8, instr->dst, low, Tuple::InsertBefore, instr);
    }
    return result;
}

// @ 0x1024ae30 forced frame align on; prio k322 80
Tuple *CgiInsertQuadImmediate(Tuple *instr, Tuple **args)
{
    if (IsKind(args[2], 7) && IsKind(args[3], 7))
        return CgiExpandMMIntrin(instr, 4, args);
    Tuple *value = LoMakeTmpVarReg(g_103fa5d4);
    Tuple::MakeUnary(0x142, g_103fa5d4, value, args[0], Tuple::InsertBefore, instr);
    Tuple *field = LoMakeTmpVarReg(g_103fa5d4);
    Tuple::MakeUnary(0x142, g_103fa5d4, field, args[1], Tuple::InsertBefore, instr);
    Tuple *control = LoMakeTmpVarReg(g_103fa5e4);
    Tuple *length = LoMakeTmpVarReg(g_103fa5e4);
    Tuple *index = LoMakeTmpVarReg(g_103fa5e4);
    Tuple *lengthByte = Tuple::MakeReg(0x4fb, g_103fa5dc, SymMakeEquiv(length->sym, g_103fa5dc, 1, 0), 0);
    Tuple *indexByte = Tuple::MakeReg(0x4fb, g_103fa5dc, SymMakeEquiv(index->sym, g_103fa5dc, 1, 0), 0);
    Tuple::MakeUnary(0x13b, g_103fa5dc, lengthByte, LoForceOprToType(args[3], g_103fa5dc, instr), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0xa, g_103fa5e4, length, length, Tuple::MakeIntConst(g_103fa5e4, 0x3f), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x288, g_103fa5e4, control, length, Tuple::MakeIntConst(g_103fa5dc, 8), Tuple::InsertBefore, instr);
    Tuple::MakeUnary(0x13b, g_103fa5dc, indexByte, LoForceOprToType(args[2], g_103fa5dc, instr), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0xa, g_103fa5e4, index, index, Tuple::MakeIntConst(g_103fa5e4, 0x3f), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x16d, g_103fa5e4, control, control, index, Tuple::InsertBefore, instr);
    Tuple::MakeTernary(0x1c8, g_103fa5d4, field, field, control, Tuple::MakeIntConst(g_103fa5dc, 4), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x2bf, g_103fa5d4, value, value, field, Tuple::InsertBefore, instr);
    return Tuple::MakeUnary(0x142, instr->dst->type, instr->dst, value, Tuple::InsertBefore, instr);
}

// @ 0x1024e800 forced frame align on; reg t627 eax
Tuple *CgiReadTSCP(Tuple *instr, Tuple **args)
{
    Tuple *low = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *eax = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(low->sym, g_103fa5e4, 4, 0), 0);
    Tuple *high = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *edx = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(high->sym, g_103fa5e4, 4, 0), 0);
    Tuple *aux = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *ecx = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(aux->sym, g_103fa5e4, 4, 0), 0);
    low->reg = tls_113f4 + 1;
    eax->reg = tls_113f4 + 17;
    high->reg = tls_113f4 + 3;
    edx->reg = tls_113f4 + 19;
    aux->reg = tls_113f4 + 2;
    ecx->reg = tls_113f4 + 18;
    Tuple *t = Tuple::MakeInstrNoSrc(0x2c4, g_103fa5e4, eax, Tuple::InsertBefore, instr);
    Tuple::AppendDst(t, edx);
    Tuple::AppendDst(t, ecx);
    // the processor number goes to memory
    Tuple *address = args[0];
    address = Tuple::MakeTmpUnary(LoMOVorLEA(address), ((ThreadBlock *)tls_0)->state.addressType, address,
                                  Tuple::InsertBefore, instr);
    Tuple *memory = Tuple::MakeIndir(0x4fe, g_103fa5e4, 0, 0, address->dst, 0, 1, 0xff);
    Tuple *store = Tuple::MakeUnary(0x13b, g_103fa5c4, memory, ecx, Tuple::InsertBefore, instr);
    if (tls_dcf4 && !FWvmSafe.value)
        Tuple::AppendDst(store, Tuple::MakeSymSet(MscGetSrcPasIndex(instr)));
    Tuple *dst = instr->dst;
    if (dst && HasSymbol(dst)) {
        Tuple::MakeBinary(0x288, g_103fa5e8, high, high, Tuple::MakeIntConst(g_103fa5dc, 0x20), Tuple::InsertBefore, instr);
        Tuple::MakeBinary(0x16d, g_103fa5e8, low, low, high, Tuple::InsertBefore, instr);
        Tuple::MakeUnary(0x13b, g_103fa5e8, dst, low, Tuple::InsertBefore, instr);
    } else {
        Tuple *use = Tuple::MakeExcept(0x577, g_103fa5ec);
        Tuple::AppendSrc(use, low);
        Tuple::AppendSrc(use, high);
        Tuple::InsertBefore(instr, use);
    }
    return t;
}
