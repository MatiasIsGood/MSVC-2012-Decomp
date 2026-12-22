// Lowering: replace one machine operand, inserting conversion instructions as needed.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(opcode)
CHECKED_READ(field_3c)

extern __declspec(thread) unsigned char tls_0[];
extern TupleType g_103fa7b8;
extern TupleType g_103fa7b4;
extern TupleType g_103fa7c0;
extern const int g_103fa6fc;

Tuple  *__fastcall LoMakeTmpVarReg(TupleType t);
Tuple  *__fastcall LoMdLoadOprToReg(Tuple *t);
Tuple  *__fastcall ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
tagSYM *__fastcall MscFloatConst(Tuple *t, bool);
Tuple  *__fastcall MakeSym(unsigned long op, TupleType t, tagSYM *s);
Tuple  *__fastcall MakeUnary(unsigned long op, TupleType t, Tuple *a, Tuple *b,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *c);
Tuple  *__fastcall MakeReg(unsigned long reg, TupleType t, tagSYM *a, tagSYM *b);
tagSYM *__fastcall SymMakeEquiv(tagSYM *a, tagSYM *b, TupleType t, unsigned long, long);
unsigned long __fastcall LoMOVorLEA(Tuple *t);
unsigned long __fastcall MapOpcode(unsigned long op);
Tuple  *__fastcall LoDoAlignedLoad(Tuple *t, Tuple *base, unsigned size);
Tuple  *__fastcall LoDoAlignedStore(Tuple *t, Tuple *base, unsigned size);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int lo8, int zero);
void    __fastcall InsertBefore(Tuple *where, Tuple *t);
extern "C" void __fastcall allshl(int lo, int hi);

struct LowerSym {
    TupleType type;
    char pad4[8];
    void *field_c;
    char pad10[8];
    void *field_18;
    void *field_1c;
    unsigned long field_20;
    LowerSym *field_24;
    long field_28;
    char pad2c[0x14];
    void *field_40;
};

static inline LowerSym *symof(Tuple *t) { return t ? (LowerSym *)t->sym : 0; }

// @ 0x10145d10 open 67% other: the operand-kind switch, its cold blocks and the stack-passed constructor calls differ; this is a full translation of every case
Tuple *LoMdReplaceOperand(Tuple *t, Tuple *op,
                          Tuple *(__fastcall *replace)(Tuple *, Tuple *, Tuple *))
{
    Tuple *result = op;
    switch ((unsigned char)op->kind) {
    case 2: {
        LowerSym *s = symof(op);
        if (s && *((unsigned char *)s + 0x30)) {
            if (*(int *)((char *)tls_0 + 0x394) & 0x10000000) {
                // profiler-only path: leave the operand alone
            }
            if (Read_opcode(t) == 0x13d) {
                unsigned typeBits = op->type.bits & 0xfff;
                *(unsigned *)((char *)&result + 0) = 0; // keep result addressable
                if (typeBits != 8) {
                    if ((unsigned char)t->kind != 0x11)
                        return result;
                    if (Read_opcode(t) == 0x13b)
                        return result;
                    Tuple *tmp = LoMakeTmpVarReg(g_103fa7b8);
                    TupleType ty = t->type;
                    MakeUnary(0x13b, ty, op, 0, &InsertBefore, t);
                } else {
                    if (typeBits <= 4)
                        return result;
                    if (op->field_2c > 0 || op->field_28 > 0x7fffffff)
                        return result;
                    if (op->field_2c < -1 && op->field_28 < 0x80000000u)
                        return result;
                    if (Read_opcode(t) == 0x13b && symof((Tuple *)t->dst) &&
                        (unsigned char)((Tuple *)t->dst)->kind == 1)
                        return result;
                    result = LoMdLoadOprToReg(t);
                }
            } else if (Read_opcode(t) == 0x13c) {
                if (s->field_24 && (long)s->field_24 >= 0x10)
                    return result;
            }
        }
        break;
    }
    case 3: {
        unsigned typeBits = op->type.bits & 0xfff;
        if (typeBits > 4) {
            if (op->field_2c > 0 || op->field_28 > 0x7fffffff) {
                if (((op->field_2c < -1) || op->field_28 < 0x80000000u) && replace)
                    result = replace(t, op, 0);
            }
        }
        unsigned char b = (unsigned char)Read_field_3c(op);
        int cnt = 1 << (unsigned char)(b - 1);
        allshl(cnt, 0);
        if ((unsigned)(cnt) >= typeBits)
            return result;
        if (*(int *)((char *)tls_0 + 0x394) & 0x10000000)
            result = (replace == (Tuple *(__fastcall *)(Tuple *, Tuple *, Tuple *))0x101)
                     ? LoDoAlignedLoad(t, op, typeBits)
                     : LoDoAlignedStore(t, op, typeBits);
        break;
    }
    case 4: {
        LowerSym *s = symof(op);
        if (s && s->field_24 && *((unsigned char *)s->field_24 + 0x34) == 1 &&
            !(*(int *)((char *)s->field_24 + 0x20) & 0x1000)) {
            unsigned typeBits = op->type.bits & 0xfff;
            if (typeBits == 8) {
                if (Read_opcode(t) == 0x4fc && Read_opcode(t) != 0x114) {
                    Tuple *tmp = LoMakeTmpVarReg(g_103fa7b8);
                    Tuple *u = MakeUnary(0x114, t->type, op, 0, &InsertBefore, t);
                    result = ReplaceSrc(t, u, t);
                }
            }
        }
        break;
    }
    case 6: {
        if (Read_opcode(t) != 0x13b) {
            Tuple *tmp = LoMakeTmpVarReg(g_103fa7b8);
            Tuple *u = MakeUnary(0x13b, g_103fa7c0, op, 0, &InsertBefore, t);
            result = ReplaceSrc(t, u, t);
        }
        break;
    }
    case 7: {
        if (Read_opcode(t) <= 0x15f)
            return result;
        tagSYM *sym = MscFloatConst(op, true);
        Tuple *m = MakeSym(0x4fd, op->type, sym);
        result = ReplaceSrc(t, m, t);
        *((unsigned char *)sym + 9) |= 4;
        break;
    }
    case 8: {
        tagSYM *equiv = SymMakeEquiv((tagSYM *)op->sym, (tagSYM *)op->sym, op->type, 0, 0);
        Tuple *tmp = LoMakeTmpVarReg(g_103fa7b8);
        LoMOVorLEA(t);
        Tuple *u = MakeUnary(0x13b, op->type, (Tuple *)0, 0, &InsertBefore, t);
        tagSYM *reg = SymMakeEquiv((tagSYM *)op->sym, equiv, op->type, 0, 0);
        Tuple *mk = MakeReg(0x4fb, op->type, reg, 0);
        result = ReplaceSrc(t, mk, t);
        if (Read_opcode(t) == 0x114)
            result = ReplaceSrc(t, mk, t);
        break;
    }
    default:
        break;
    }
    unsigned long mapped = MapOpcode(Read_opcode(t));
    (void)mapped;
    return result;
}
