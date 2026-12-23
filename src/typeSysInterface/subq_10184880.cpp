// Devirtualizes a call: replaces the callee operand with the real code address (typeSysInterface.obj).
// Partial: the mainline is reconstructed; the long cold devirtualization sequence is only sketched.
struct tagFUNC;
struct tagSYMBOL;

class TupleType {
public:
    unsigned bits;
};

class Tuple;
struct tagSYM { char field_0[0x18]; Tuple *def; };

class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    unsigned opcode;              // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;               // 0x10
    unsigned field_14;
    Tuple *prev;                  // 0x18
    unsigned operandFlags;        // 0x1c
    unsigned short line;          // 0x20
    unsigned short symbolTag;
    union { int field_24; tagSYM *sym; };
    union { int field_28; void *reg; };
    union { int field_2c; Tuple *parameters; };
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    static Tuple *AppendSrc(Tuple *, Tuple *);
};

extern int fEasyDebugHelper;
extern TupleType g_103f34e4;
extern TupleType g_103f35ec;
extern char g_1002b998[];

Tuple *MakeCodeAddr(unsigned, tagSYMBOL *);
void ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
void SduRemoveNoEffectDef(Tuple *);
void Free(Tuple *);
Tuple *MakeTmpVar(TupleType);
Tuple *MakeUnary(unsigned, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
Tuple *MakeIntConst(TupleType, long, int);
Tuple *MakeTmpUnary(unsigned, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
Tuple *MakeUserAddr(Tuple *, ...);
Tuple *libentry(char *, unsigned);
Tuple *MakeCall(unsigned, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), int);
void InsertBefore(Tuple *, Tuple *);

namespace TypeSystem {

// @ 0x10184880 open 66%
void __fastcall DevirtualizeCall(unsigned, tagFUNC *, Tuple *t, unsigned, unsigned long, tagSYMBOL *sym)
{
    Tuple *codeAddr = MakeCodeAddr(0x505, sym);
    Tuple *src = t->src;
    if (fEasyDebugHelper != 0) {
        Tuple *tmp = MakeTmpVar(src->type);
        Tuple *unary = MakeUnary(0x510, tmp->type, tmp, 0, InsertBefore, src);
        Tuple *a1 = MakeIntConst(g_103f34e4, 0, 0);
        Tuple *a2 = MakeIntConst(g_103f34e4, 0, 0);
        Tuple *a3 = MakeIntConst(g_103f34e4, 0, 0);
        Tuple *a4 = MakeIntConst(g_103f34e4, 0, 0);
        Tuple *u1 = MakeTmpUnary(0x50d, a1->type, a1, InsertBefore, t);
        Tuple *u2 = MakeTmpUnary(0x50d, a2->type, a2, InsertBefore, t);
        Tuple *u3 = MakeTmpUnary(0x50d, a3->type, a3, InsertBefore, t);
        Tuple *u4 = MakeTmpUnary(0x50d, a4->type, a4, InsertBefore, t);
        Tuple *u5 = MakeTmpUnary(0x50d, tmp->type, tmp, InsertBefore, t);
        Tuple *addr = MakeUserAddr(libentry(g_1002b998, 0), 0);
        Tuple *call = MakeCall(0x545, g_103f35ec, addr, 0, t, InsertBefore, 0);
        Tuple::AppendSrc(call, a1->dst);
        Tuple::AppendSrc(call, u1->dst);
        Tuple::AppendSrc(call, u2->dst);
        Tuple::AppendSrc(call, u3->dst);
        Tuple::AppendSrc(call, u4->dst);
        Tuple::AppendSrc(call, u5->dst);
        ReplaceAndUnlinkSrc(t, src, codeAddr);
        return;
    }
    ReplaceAndUnlinkSrc(t, src, codeAddr);
    Tuple *def = src->src;
    if (def && ((1 << def->kind) & 6) && def->sym->def)
        SduRemoveNoEffectDef(def);
    if (src->dst != 0) {
        Tuple *d = src->dst;
        if (d && ((1 << d->kind) & 6) && d->sym->def)
            SduRemoveNoEffectDef(d);
    }
    Free(src);
}

}
