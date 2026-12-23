// Functions of lur.obj and lowerw.obj: the final-value code of unrolled loops and the
// lowering of a WVM operand.
#include "tuple.h"
#include "lur.h"

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

// The compiler's symbol, as these functions read it. Offsets are from 17.00.61030.
#pragma pack(push, 1)
struct tagSYM {
    unsigned field_0;                              // 0x0: the symbol's type
    tagSYMBOL *field_4;                             // 0x4
    unsigned char field_8;                         // 0x8
    char field_9[0x2e];                            // 0x9
    Tuple *labelTarget;                            // 0x37: a label's target
};
#pragma pack(pop)

// A symbolic constant: its value is a 64-bit number at 0x28.
struct IntConstant {
    char pad_0[0x28];
    __int64 value;
};

// The unroller's record of a loop, as far as this function reads it.
struct UnrollInfo {
    char pad_0[0x44];
    IntConstant *stride;                           // 0x44
    Tuple *iv;                                     // 0x48
};

// A secondary induction variable.
struct tagSEC {
    Tuple *iv;                                     // 0x0
    IntConstant *stride;                           // 0x4
    char pad_8[8];                                 // 0x8
    int field_10;                                  // 0x10
    tagSEC *next;                                  // 0x14
};

// What t->field_24 points at when a tuple holds an operand.
struct OperandDesc {
    char pad_0[0x18];
    Tuple *field_18;                               // 0x18
};

// A symbol's descriptor, reached through tagSYMBOL+0x54.
struct FuncDescr {
    char pad_0[4];
    tagSYMBOL *field_4;                            // 0x4
    char pad_8[0xc];
    signed char field_14;                          // 0x14
};

struct SymbolHead {
    char pad_0[0x54];
    FuncDescr *field_54;                           // 0x54
};

// The thread's WVM state.
struct WvmState {
    char pad_0[0x398];
    unsigned char flags_398;                       // 0x398
};
struct WvmTls {
    char pad_0[0x850];
    WvmState *field_850;                           // 0x850
};
extern __declspec(thread) WvmTls tls_0;

extern AccessControlled<int, ValidateNoWorkerWrite> ClrCallIL;
extern TupleType g_103fa118, g_103fa108, g_103fa120, g_103fa124, g_103f99c4;
extern Tuple *g_103f9b18[];

tagSYMBOL *__fastcall newlabel();
int __fastcall LurCanRenameSecondaryIV(tagSEC *sec);

void __fastcall WvmLoOperand(tagFUNC *func, Tuple *t);
void __fastcall WvmLoExpr(tagFUNC *func, Tuple *t);
void __fastcall WvmLoLoadSym(Tuple *t);
void __fastcall WvmLoSymbolAddr(Tuple *t);
void __fastcall WvmLoIntConst(Tuple *t);
void __fastcall WvmLoIntrin(tagFUNC *func, Tuple *t);
Tuple *__fastcall WvmMakeInstr(unsigned opcode, TupleType type);
Tuple *__fastcall WvmMakeUnary(unsigned opcode, TupleType type, Tuple *t);
Tuple *__fastcall WvmMakeIndirLoadStore(TupleType type, unsigned char a, int b, int c);
char __fastcall WvmSymRequiresIndir(tagSYM *sym);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
tagSYMBOL *__fastcall WvmLoGetFuncDescrSym(tagSYMBOL *sym, unsigned char flag);
Tuple *__fastcall MakeUserVar(tagSYMBOL *sym);
void __fastcall ChangeToExtract(Tuple *t);
Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
Tuple *__fastcall AppendSrc(Tuple *a, Tuple *b);
extern "C" int __fastcall GetIndex(void *type);

static __forceinline void setSourceLine(Tuple *t, unsigned line)
{
    __assume(line <= 0xffff);
    t->line = (unsigned short)line;
}

// @ 0x101ad630 open 86% regalloc: the profile's block order and register choices are not reproduced; the stride multiply keeps amount in esi and pushes the constant's fields from memory
void __fastcall LurGenFinalValueCode(tagLOOP *loop, Tuple *branch, Tuple *where, Tuple *iv, int amount)
{
    if (amount || loop->field_44) {
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertBefore(where, label);
        setSourceLine(label, where->line);
        Tuple::RemoveFromBranchList(((tagSYM *)branch->src->field_24)->labelTarget, branch);
        branch->src->field_24 = (int)label->field_2c;
        Tuple::AddToBranchList(label, branch);
        Tuple *last = label;
        if (iv && amount > 0) {
            IntConstant *stride = ((UnrollInfo *)loop->lur)->stride;
            Tuple *step = Tuple::MakeTmpBinary(0x52c, iv->type, Tuple::Copy(iv, 0),
                                               Tuple::MakeIntConst(iv->type, (__int64)amount * stride->value),
                                               Tuple::InsertAfter, label);
            setSourceLine(step, branch->line);
            Tuple *dst = step->dst;
            last = Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(iv, 0), Tuple::Copy(dst, 0),
                                    Tuple::InsertAfter, step);
            setSourceLine(last, step->line);
        }
        tagSEC *sec = (tagSEC *)loop->field_44;
        while (sec) {
            if (LurCanRenameSecondaryIV(sec)) {
                iv = sec->iv;
                int k = sec->field_10 ? amount : amount + 1;
                Tuple *step = Tuple::MakeTmpBinary(0x52c, iv->type, Tuple::Copy(iv, 0),
                                                   Tuple::MakeIntConst(iv->type, (__int64)k * sec->stride->value),
                                                   Tuple::InsertAfter, last);
                setSourceLine(step, last->line);
                Tuple *dst = step->dst;
                last = Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(iv, 0), Tuple::Copy(dst, 0),
                                        Tuple::InsertAfter, step);
                setSourceLine(last, step->line);
            }
            sec = sec->next;
        }
        Tuple::MakeBranch(0x547, 0, where, 0, 0, Tuple::InsertAfter, last);
    }
}

// @ 0x10184170 open 73% frame: the original aligns the frame (and esp,-8) and splits its cold blocks; ours is ebp-based with the hot path only
unsigned char __fastcall WvmLoIndirAddr(tagFUNC *func, Tuple *t, int flag)
{
    unsigned char result = (unsigned char)t->field_3c;
    Tuple *src = t->src;
    if (src) {
        unsigned mask = 1u << src->kind;
        if ((mask & 6) && ((OperandDesc *)src->field_24)->field_18) {
            Tuple *x = (Tuple *)((OperandDesc *)src->field_24)->field_18;
            if (x->kind == 0x12 && x->intrinNum == 0xba5) {
                Tuple *y = (Tuple *)((OperandDesc *)x->src->field_24)->field_18;
                Tuple *z = y->src;
                if (flag == 0) {
                    if (z->kind == 3) {
                        tagSYM *sym = (tagSYM *)z->field_24;
                        if (!(sym->field_8 == 3 || sym->field_8 == 4 || sym->field_8 == 5 ||
                              sym->field_8 == 6 || WvmSymRequiresIndir(sym))) {
                            ChangeToExtract(z);
                            ChangeLeafType(z, *(TupleType *)&sym->field_0);
                            WvmLoLoadSym(z);
                            return result;
                        }
                    } else if (((1u << z->kind) & 6) != 0 && ((OperandDesc *)z->field_24)->field_18) {
                        Tuple *x2 = (Tuple *)((OperandDesc *)z->field_24)->field_18;
                        if (x2->kind == 0x12 && x2->intrinNum == 0xba6) {
                            Tuple *a = (Tuple *)((OperandDesc *)x2->src->next->field_24)->field_18;
                            WvmLoOperand(func, ((OperandDesc *)x2->src->field_24)->field_18->src);
                            if (x2->src->operandFlags & 0x100)
                                WvmMakeInstr(0x6aa, g_103f99c4);
                            WvmMakeUnary(0x691, x2->type, a->src);
                            return result;
                        }
                    }
                }
                WvmLoOperand(func, z);
                return result;
            }
            if (x->kind == 0x12) {
                if (x->intrinNum == 0xba6 || x->intrinNum == 0x21e || x->intrinNum == 0x608 ||
                    x->intrinNum == 0xbad || x->intrinNum == 0xba7) {
                    WvmLoIntrin(func, x);
                    return result;
                }
            }
        }
        WvmLoOperand(func, src);
    }
    if (t->dst) {
        WvmLoOperand(func, t->dst);
        if (t->src)
            WvmMakeInstr(0x60e, t->src->type);
    }
    if (t->field_38 || (!t->src && !t->dst)) {
        WvmLoIntConst(Tuple::MakeIntConst(g_103fa118, t->field_38));
        Tuple *x = t->src ? t->src : t->dst;
        if (x)
            WvmMakeInstr(0x60e, x->type);
    }
    return result;
}

// @ 0x100eb820 open 76% frame: the original aligns the frame (and esp,-8) and splits its cold blocks; ours is ebp-based with the hot path only
void __fastcall WvmLoOperand(tagFUNC *func, Tuple *t)
{
    unsigned char kind = t->kind;
    unsigned mask = 1u << kind;
    if ((mask & 6) && ((OperandDesc *)t->field_24)->field_18) {
        WvmLoExpr(func, (Tuple *)((OperandDesc *)t->field_24)->field_18);
        return;
    }
    switch (kind) {
    case 2:
        WvmLoLoadSym(t);
        return;
    case 3:
        WvmLoSymbolAddr(t);
        return;
    case 4: {
        tagSYM *sym = SymMakeUserVar((tagSYMBOL *)t->field_24);
        if (t->opcode != 0x505)
            return;
        if (ClrCallIL.value || (tls_0.field_850->flags_398 & 1)) {
            WvmMakeUnary(0x5f0, t->type, t);
            return;
        }
        tagSYMBOL *s = sym->field_4;
        FuncDescr *d = ((SymbolHead *)s)->field_54;
        if (d && d->field_14 >= 0 && d->field_14 <= 5) {
            WvmMakeUnary(0x5f0, t->type, t);
            return;
        }
        tagSYMBOL *u = d->field_4;
        if (!u) {
            WvmLoGetFuncDescrSym(s, 0);
            u = ((SymbolHead *)s)->field_54->field_4;
        }
        WvmMakeUnary(0x693, t->type, MakeUserVar(u));
        return;
    }
    case 6: {
        unsigned char r = WvmLoIndirAddr(func, t, 0);
        Tuple *src = t->src;
        TupleType type = t->type;
        unsigned char kind = src->kind;
        unsigned mask = 1u << kind;
        if ((mask & 6) && ((OperandDesc *)src->field_24)->field_18) {
            Tuple *x = (Tuple *)((OperandDesc *)src->field_24)->field_18;
            if (x->kind == 0x12 && x->intrinNum == 0xba5) {
                if (t->operandFlags & 0x100)
                    WvmMakeInstr(0x6aa, g_103f99c4);
                WvmMakeUnary(0x691, type, ((OperandDesc *)x->src->next->field_24)->field_18->src);
                return;
            }
        }
        if ((mask & 6) && ((OperandDesc *)src->field_24)->field_18 &&
            ((Tuple *)((OperandDesc *)src->field_24)->field_18)->kind == 0x12) {
            Tuple *x = (Tuple *)((OperandDesc *)src->field_24)->field_18;
            if (x->intrinNum == 0xba7) {
                Tuple *made;
                if ((type.bits & 0x1f000) == 0x7000) {
                    made = WvmMakeInstr(0x683, type);
                } else {
                    TupleType ty = (t->flags & 0x80) ? g_103fa120 : type;
                    made = WvmMakeInstr((unsigned)(int)g_103f9b18[GetIndex(&ty)], type);
                }
                if (made->opcode == 0x683)
                    AppendSrc(made, ((OperandDesc *)x->src->next->next->field_24)->field_18->src);
                return;
            }
        }
        WvmMakeIndirLoadStore((t->flags & 0x80) ? g_103fa120 : type, r, (t->operandFlags >> 8) & 1, 1);
        return;
    }
    case 7:
        WvmLoIntConst(t);
        return;
    default: {
        TupleType ty;
        unsigned op;
        if (TupleType::EquivType(t->type, g_103fa108)) {
            ty = g_103fa108;
            op = 0x5f4;
        } else {
            ty = g_103fa124;
            op = 0x5f5;
        }
        WvmMakeUnary(op, ty, t);
        return;
    }
    }
}
