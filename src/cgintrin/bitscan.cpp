// Lowers _BitScanForward / _BitScanReverse intrinsics into UTC tuples.
#include "accessors.h"

CHECKED_READ(sym)
CHECKED_READ(kind)

struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    char pad_00[0x0c];
    unsigned char kind;    // 0x0c
    char pad_0d[0x0b];
    Tuple *value;          // 0x18
    char pad_1c[0x08];
    tagSYM *sym;           // 0x24
    tagSYM *reg;           // 0x28
    char pad_2c[0x08];
    Tuple *dst;            // 0x34
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static Tuple *__fastcall MakeTmpReg(TupleType type);
    static Tuple *__fastcall AppendDst(Tuple *instr, Tuple *dst);
    static Tuple *__fastcall MakeReg(unsigned long op, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b, unsigned int pas, unsigned char flags);
    static Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *pos);
};

struct tagSYM {
    char pad_00[0x08];
    unsigned char kind_8;  // 0x08
    char pad_09[0x0f];
    Tuple *value;          // 0x18
};

Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
Tuple *__fastcall LoForceOprToType(Tuple *arg, Tuple *instr, TupleType type);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);
unsigned int __fastcall MscGetDstPasIndex(Tuple *instr);

static __forceinline unsigned Size(const TupleType &type)
{
    __assume(&type != 0);
    return type.bits & 0xfff;
}

extern TupleType g_103fa5dc;
extern TupleType g_103fa5e4;
extern TupleType g_103fa5e8;
extern TupleType g_103fa608;
extern const unsigned long SymExtractOpcode[];

// The part of the thread's state that starts at offset 8 of its block.
struct ThreadState {
    char field_0[0xdcec];
    int field_dcec;     // the block's offset 0xdcf4
    char field_dcf0[0x113ec - 0xdcf0];
    char *machineRegs;  // the block's offset 0x113f4
};
extern __declspec(thread) ThreadState tls_8;
extern int g_103f99a4; // FWvmSafe

// @ 0x10249400 open 88% regalloc: with `cse L26#1 off; frame align pad` only two register choices of the kind == 3 branch are left (args[0] in eax for ecx, and the size computed in edx, not in ecx and copied); the build shares the size of the two SymMakeEquiv calls, the original computes it twice
Tuple *__fastcall CgiBitScan(Tuple *instr, TupleType type, unsigned long op, Tuple **args)
{
    int hasDst = instr->dst && Read_kind(instr->dst) != 0xb;
    Tuple *tmp = LoMakeTmpVarReg(type);
    Tuple *res = Tuple::MakeUnary(op, type, tmp, LoForceOprToType(args[1], instr, type), Tuple::InsertBefore, instr);
    Tuple *cc;
    if (hasDst) {
        cc = Tuple::MakeTmpReg(g_103fa608);
        Read_sym(cc)->value = res;
        ThreadState *state = &tls_8;
        __assume(state != 0);
        cc->reg = (tagSYM *)(state->machineRegs + 0x89e4);
        Tuple::AppendDst(res, cc);
    }

    Tuple *ret;
    if (args[0]->kind == 3) {
        TupleType ty = g_103fa5e4;
        tagSYM *sym = args[0]->sym;
        tagSYM *s1 = SymMakeEquiv(sym, ty, Size(ty), 0);
        ret = Tuple::MakeUnary(
            0x13b,
            ty,
            Tuple::MakeSym(SymExtractOpcode[sym->kind_8], ty, s1),
            Tuple::MakeReg(0x4fb, ty, SymMakeEquiv(Read_sym(tmp), ty, Size(ty), 0), 0),
            Tuple::InsertBefore,
            instr);
    } else {
        Tuple *addr = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, addr, args[0], Tuple::InsertBefore, instr);
        ThreadState *state = &tls_8;
        __assume(state != 0);
        unsigned int pas = (state->field_dcec && !g_103f99a4) ? MscGetDstPasIndex(instr) : 0;
        ret = Tuple::MakeUnary(
            0x13b,
            g_103fa5e4,
            Tuple::MakeIndir(0x4fe, g_103fa5e4, 0, 0, addr, 0, pas, 0xff),
            Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(Read_sym(tmp), g_103fa5e4, 4, 0), 0),
            Tuple::InsertBefore,
            instr);
    }

    if (hasDst) {
        ret = Tuple::MakeUnary(
            0x27b,
            g_103fa5dc,
            Tuple::MakeReg(0x4fb, g_103fa5dc, SymMakeEquiv(Read_sym(instr->dst), g_103fa5dc, 1, 0), 0),
            cc,
            Tuple::InsertBefore,
            instr);
    }
    return ret;
}
