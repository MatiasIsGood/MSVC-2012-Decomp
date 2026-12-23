// @ 0x10045940 open 44% partial: entry, constant-arm table, pricing and the SETcc emit core are reconstructed; the 64-bit arm normalisation and the profile-moved cold tails are approximated
// QuesTrySetCCPattern (question.obj): tries to lower a ?: whose arms are
// integer constants into a SETcc instruction (or prices that lowering).
//
// Reconstructed from the original listing block by block. Where the exact
// source shape is unknown the block is written as the operation it performs
// and the original block is named in a comment.
#include "tuple.h"

struct tagSYM {
    char pad_0[0x18];
    Tuple *definition;                          // 0x18
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dd08;      // Speed
extern __declspec(thread) char *tls_113f4;   // the physical register symbols

extern const unsigned char TupCCUnsigned[];
extern const unsigned char TupCCInverse[];
extern const int TupCCEncode[];
extern const int MdCCToSetccInstr[];

extern const unsigned char g_10006114[];
extern const unsigned char g_1000613a[];
extern const unsigned char g_1000613c[];
extern const unsigned char g_1000614a[];
extern const unsigned short g_100126e4[];
extern const unsigned short g_100126e6[];
extern const int g_10012710[];
extern TupleType g_103fa838;

Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
Tuple *__fastcall MakeReg(unsigned long op, TupleType type, tagSYM *a, tagSYM *b);
Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
Tuple *__fastcall MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset,
                         Tuple *a, Tuple *b);
void __fastcall InsertBefore(Tuple *, Tuple *);
unsigned char __fastcall LoCorrectRelativeCCForNanCompare(Tuple *, unsigned char, bool);

Tuple *__fastcall QuesTrySetCCPattern(Tuple *t, unsigned int *cost, int doit)
{
    Tuple *cond = t->src;
    Tuple *armA = cond->next;
    Tuple *armB = armA->next;
    Tuple *definition = cond->sym->definition;
    Tuple *dst = t->dst;
    TupleType dstType = dst->type;
    unsigned char cc = (unsigned char)t->field_3c;
    unsigned char flag = ((unsigned char *)t)[0x3d];
    unsigned baseType = definition->type.BaseType();
    unsigned char kindA = armA->kind;
    unsigned char kindB = 0;
    unsigned short width = 1;
    unsigned short op = 0;
    unsigned short aux = 0;
    int isByte;
    __int64 vA, vB, diff, mag;
    unsigned char enc;
    unsigned setcc;
    Tuple *tmp;
    Tuple *result;

    if (baseType == 2)
        cc = TupCCUnsigned[cc];

    if (kindA == 7) {
        kindB = armB->kind;
        if (kindB == kindA) {
            vA = *(__int64 *)&armA->field_28;
            vB = *(__int64 *)&armB->field_28;
            if ((unsigned __int64)(vA + 1) <= 3 && (unsigned __int64)(vB + 1) <= 3) {
                op = g_100126e4[(int)vB + (int)vA * 4];
                aux = g_100126e6[(int)vB + (int)vA * 4];
            }
        }
    }

    isByte = (dst->type.bits & 0xfff) == width;

    if (doit == 0) {
        unsigned c = g_10006114[(tls_dd08 == 0) + op * 2];
        if (op == 0x18)
            c += (g_1000613a[tls_dd08 == 0] - g_1000613c[tls_dd08 == 0]) * (isByte ? 0 : 1);
        if (tls_dd08 == 0)
            return 0;
        *cost = c;
        if (isByte == 0)
            *cost += g_1000614a[tls_dd08 == 0];
        return 0;
    }

    // The condition's definition gets the first temporary register symbol.
    cond->field_28 = (int)(tls_113f4 + 0x89e4);
    tmp = LoMakeTmpVarReg(dstType);
    enc = TupCCEncode[cc];
    setcc = MdCCToSetccInstr[enc];

    // The arm value is normalised against the condition's definition.
    diff = vB - vA;
    mag = diff < 0 ? -diff : diff;
    result = 0;
    if (mag != 0 && (mag & (mag - 1)) == 0 && mag <= 8 && (dstType.bits & 0xfff) >= 4) {
        cc = TupCCInverse[cc];
        flag ^= 1;
    }

    cc = LoCorrectRelativeCCForNanCompare(definition, cc, flag == 0);

    if (isByte) {
        MakeUnary(0x13b, g_103fa838, tmp, MakeIntConst(g_103fa838, 0), InsertBefore, t);
        result = MakeReg(0x4fb, g_103fa838, SymMakeEquiv(tmp->sym, g_103fa838, 1, 0), 0);
    } else {
        switch (op) {
        case 1:
        case 4:
            result = MakeBinary(g_10012710[op], dstType, tmp,
                                MakeIntConst(dstType, 0), 0, InsertBefore, t);
            break;
        case 5:
            result = MakeEa(0x501, dstType, 0, 0, tmp, t);
            result = MakeUnary(0x114, g_103fa838, result, tmp, InsertBefore, t);
            break;
        case 7:
            result = MakeBinary(0x29e, g_103fa838, MakeIntConst(g_103fa838, 0), tmp, MakeIntConst(g_103fa838, 0),
                                InsertBefore, t);
            break;
        case 8:
            result = MakeBinary(0xa, g_103fa838, MakeIntConst(g_103fa838, 0), tmp, MakeIntConst(g_103fa838, 0),
                                InsertBefore, t);
            break;
        default:
            result = MakeUnary(0x13b, g_103fa838, MakeReg(0x4fb, g_103fa838, SymMakeEquiv(tmp->sym, g_103fa838, 1, 0), 0),
                               MakeIntConst(g_103fa838, 0), InsertBefore, t);
            break;
        }
    }
    MakeUnary(setcc, g_103fa838, result, tmp, InsertBefore, t);
    return result;
}
