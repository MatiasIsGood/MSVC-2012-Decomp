// @ 0x10045180 open 78% other: whole body reconstructed from the listing (prologue/entry tests, constant-pair classification, CC-table pricing, the MakeUnary/MakeBinary emit chain and the 0xb..0x12 switch arms); remaining differences are source-level details in the middle classification and pricing paths, register allocation and the profiled block order
// QuesTrySBBPattern (question.obj): price or build the sbb form of the ?: in t.
// build: /Oy
#include "tuple.h"

struct tagSYM {
    char field_0[0x18];
    Tuple *definition;
};

extern __declspec(thread) char tls_8[];

extern unsigned char g_10006114[];
extern unsigned char g_1000613a[];
extern unsigned char g_10006142[];
extern unsigned char g_10006146[];
extern unsigned char g_10006148[];
extern unsigned long g_10012710[];

Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
void __fastcall InsertBefore(Tuple *a, Tuple *b);
Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
Tuple *__fastcall Copy(Tuple *t, int pool);
Tuple *__fastcall AppendDst(Tuple *a, Tuple *b);
void __fastcall Remove(Tuple *a, tagSYM *b);
void __fastcall LoRemoveSDSU(Tuple *t);
void __fastcall SwapSrcs(Tuple *t);

Tuple *__fastcall QuesTrySBBPattern(Tuple *t, unsigned *cost, int doit)
{
    Tuple *dst = t->dst;
    unsigned char cc = (unsigned char)t->field_3c;
    Tuple *cond = t->src;
    Tuple *def = cond->sym->definition;
    Tuple *savedT = t;
    unsigned *savedCost = cost;
    int flag40 = 0;
    int flag30 = 1;
    int one = 1;
    int flag3c = 0;
    int flag4c = 0;
    Tuple *local1c = 0;
    Tuple *local44 = 0;
    Tuple *local28 = 0;
    unsigned code = 0xb;

    if (def->opcode == 0x577) {
        *savedCost = 500;
        return 0;
    }
    if (cc == 1 || cc == 2) {
        if ((def->type.bits & 0x1f000) == 0x5000) {
            *savedCost = 500;
            return 0;
        }
    } else if ((def->type.bits & 0x1f000) == 0x2000) {
        flag40 = 1;
    } else {
        *savedCost = 500;
        return 0;
    }

    Tuple *o1 = def->src;
    int swapped = (cc == 1);
    Tuple *o2 = o1->next;
    if (o2->kind == 7 && (o2->field_28 | o2->field_2c) == 0)
        flag40 &= o2->field_28 | o2->field_2c;

    unsigned typeBits = savedT->type.bits;
    Tuple *armA = cond->next;
    Tuple *armB = armA->next;
    if (swapped) {
        Tuple *tmp = armA;
        armA = armB;
        armB = tmp;
    }
    local44 = armA;
    local28 = armB;

    if (armB->kind == 7) {
        if (armA->kind == 7) {
            int aLo = armA->field_28, aHi = armA->field_2c;
            int bLo = armB->field_28, bHi = armB->field_2c;
            if ((aLo | aHi) == 0) {
                code = 0xb;
            } else if ((bLo | bHi) != 0) {
                code = 0xc;
            } else if ((aLo & aHi) == -1) {
                code = 0xd;
            } else if (aLo != 1 || aHi != 0) {
                __int64 diff = ((__int64)bHi << 32 | (unsigned)bLo) - ((__int64)aHi << 32 | (unsigned)aLo);
                if (diff == 0)
                    code = 0xb;
                else if (diff == 1)
                    code = 0xd;
                else
                    code = 0x12;
            }
        } else if ((armA->field_28 | armA->field_2c) == 0) {
            code = 0xf;
        } else {
            int aLo = armA->field_28, aHi = armA->field_2c, bLo = armB->field_28;
            if ((aLo & aHi) == -1)
                code = 0xd;
            else if (bLo == 1 && aHi == 0)
                code = 0xc;
            else
                code = 0x12;
        }
    } else if ((armB->field_28 | armB->field_2c) == 0) {
        code = 0x11;
    } else {
        unsigned baseType = (typeBits >> 12) & 0x1f;
        if ((1u << baseType) & 0x1e) {
            Tuple *x = armB->src;
            if (x->kind == 7) {
                code = 0x10;
            } else if (baseType == 5) {
                code = 0x10;
            } else {
                flag3c = 0;
                flag4c = (x->next->kind == 7);
                code = 0xe;
            }
        } else {
            code = 0xe;
        }
    }

    unsigned char armBkind = (unsigned char)armB->kind;
    if (armB->kind == 7) {
        Tuple *x = armB->src;
        switch (x->kind) {
        case 8:
            if (x->next->kind == 6) {
                if (x->kind == 6)
                    flag4c = 1;
            } else {
                code = 0x10;
            }
            break;
        case 6:
            if (x->next->kind == 7)
                flag4c = 1;
            break;
        }
    }
    if (armBkind == 3) {
        code = 0;
        local1c = 0;
        flag30 = 0;
    } else if (armBkind == 4) {
        local1c = 0;
    } else if (armBkind == 5) {
        local1c = 0;
        code = 0x11;
    }

    if (armB->kind == 7 && (armB->field_28 | armB->field_2c) != 0) {
        if ((armA->field_28 | armA->field_2c) != 0) {
            code = 0x11;
            local28 = dst;
            local44 = cond;
        }
    }

    if (doit == 0) {
        char *state = tls_8;
        unsigned c = g_10006114[code * 2 + (*(int *)(state + 0xdd08) == 0)];
        unsigned d = g_10006146[*(int *)(state + 0xdd08) == 0] + c;
        if (flag3c == 0 && flag4c == 0)
            d += g_10006114[code * 2 + (*(int *)(state + 0xdd08) == 0)];
        else if (flag3c != 0)
            d += g_1000613a[*(int *)(state + 0xdd08) == 0];
        else
            d += (unsigned)(size_t)local1c;
        if (flag40)
            d = d - g_10006142[*(int *)(state + 0xdd08) == 0] + g_10006148[*(int *)(state + 0xdd08) == 0];
        int emitConst = 0;
        if (armBkind == 7 && (local44->field_28 | local44->field_2c) != 0
            && local28->kind == 7 && (local28->field_28 | local28->field_2c) != 0
            && (typeBits & 0xfff) >= 4) {
            if (code == 0xb || code == 0xe) {
                emitConst = 1;
            } else if (code == 0xf) {
                d -= typeBits & 0xfff;
                if ((typeBits & 0xfff) == 8 && g_10012710[code] == 3)
                    d += g_1000613a[*(int *)(state + 0xdd08) == 0];
            }
        }
        *savedCost = d;
        if (emitConst) {
            TupleType type2 = savedT->type;
            Tuple *tmp2 = LoMakeTmpVarReg(type2);
            MakeIntConst(type2, 1);
            MakeBinary(0xa, type2, tmp2, tmp2, tmp2, InsertBefore, savedT);
        }
        return 0;
    }

    cond->reg = (tagSYM *)(*(char **)(tls_8 + 0x113f4) + 0x89e4);
    if (flag30 != 0) {
        TupleType type1 = o1->type;
        LoRemoveSDSU(armB);
        Tuple *c1 = Copy(o1, 0);
        Tuple *c2 = Copy(o2, 0);
        Tuple *tmp = LoMakeTmpVarReg(type1);
        MakeUnary(0x13b, type1, tmp, c1, InsertBefore, def);
        if (tmp == 0) {
            Tuple *u = MakeUnary(0x169, type1, tmp, tmp, InsertBefore, def);
            AppendDst(u, cond);
            cond->sym->definition = u;
            Remove(def, cond->sym);
        }
        TupleType type2 = savedT->type;
        Tuple *tmp2 = LoMakeTmpVarReg(type2);
        MakeUnary(0x10a, type2, tmp2, cond, InsertBefore, savedT);
        switch (code) {
        case 0xb:
            MakeBinary(g_10012710[code], type2, tmp2, tmp2, local44, InsertBefore, savedT);
            MakeUnary(0x13b, type2, dst, tmp2, InsertBefore, savedT);
            break;
        case 0xc:
            MakeUnary(0x169, type2, tmp2, tmp2, InsertBefore, savedT);
            MakeBinary(0x29e, type2, tmp2, tmp2, MakeIntConst(type2, 1), InsertBefore, savedT);
            break;
        case 0xd:
            MakeUnary(0x16c, type2, tmp2, tmp2, InsertBefore, savedT);
            MakeBinary(0xa, type2, tmp2, tmp2, local28, InsertBefore, savedT);
            break;
        case 0xe: {
            __int64 diff = (__int64)local28->field_28 - (__int64)local44->field_28;
            MakeBinary(0xa, type2, tmp2, tmp2, MakeIntConst(type2, diff), InsertBefore, savedT);
            MakeBinary(3, type2, tmp2, tmp2, MakeIntConst(type2, 1), InsertBefore, savedT);
            break;
        }
        case 0xf:
            MakeBinary(g_10012710[code], type2, tmp2, tmp2, armA, InsertBefore, savedT);
            MakeUnary(0x13b, type2, dst, tmp2, InsertBefore, savedT);
            break;
        case 0x10:
            MakeUnary(0x169, type2, tmp2, tmp2, InsertBefore, savedT);
            MakeBinary(3, type2, tmp2, tmp2, tmp2, InsertBefore, savedT);
            break;
        case 0x11:
            MakeUnary(0x169, type2, tmp2, tmp2, InsertBefore, savedT);
            MakeUnary(0x29e, type2, tmp2, tmp2, InsertBefore, savedT);
            break;
        default:
            if (local1c != 0) {
                SwapSrcs(armA);
                MakeBinary(g_10012710[code], type2, tmp2, tmp2, armA, InsertBefore, savedT);
            } else {
                MakeBinary(g_10012710[code], type2, tmp2, tmp2, armB, InsertBefore, savedT);
            }
            MakeUnary(0x13b, type2, dst, tmp2, InsertBefore, savedT);
            break;
        }
    }
    return 0;
}
