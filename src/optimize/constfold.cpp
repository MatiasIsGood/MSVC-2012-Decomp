// Constant folding of one expression tree (optimize.obj), and the wrapper that runs the optimizer on one instruction.
// The profile had OptConstFold compiled for speed and OptInstrExpr for size: the pragmas around OptConstFold give each
// function the original's choice. The original passes whatever ecx holds as TupleType::Init's unused third argument,
// as the whole-program link does; the file keeps the plain build all the same, because under `// build: ltcg` check.py
// cannot pair OptInstrExpr's jump table, and OptConstFold came no closer there.
enum TyBaseType { TY_BLOCK = 6 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    unsigned bits;                  // bits 0..11 the size in bytes, 12..16 the base type
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN_DEFAULT); }
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

// The symbol behind a register, temporary or address operand.
struct tagSYM {
    TupleType type;                 // +0x00
    char field_4[6];
    unsigned char flags_a;          // +0x0a
    char field_b[0x0d];
    class Tuple *definition;        // +0x18: the single tuple that defines it, when it has one
    char field_1c[0x0c];
    long offset;                    // +0x28: the offset inside its base symbol
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // +0x10
    int field_14;
    int field_18;
    unsigned operandFlags;          // +0x1c
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;                    // +0x24
    union {
        __int64 value;              // +0x28: an integer constant's value
        struct {
            int field_28;
            int field_2c;
        };
    };
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34

    static unsigned char IsOpcodeCommutative(unsigned long op);
    static unsigned char IsOpcodeUnary(unsigned long op);
    static unsigned char IsOpcodeBinary(unsigned long op);
    static __int64 FixIval(__int64 value, TupleType type);
    static void RemoveSrc(Tuple *t, Tuple *src);
};

enum FPMOperation { FPM_OPERATION_UNKNOWN = 0 };

// The compiler's thread-local state, from offset 0 of the thread's block.
struct ThreadState {
    char field_0[0xf5b4];
    unsigned char optimizeExprs;    // +0xf5b4: set by Vectorize_Finish: expressions may be optimised
    char field_f5b5[0xf6ec - 0xf5b5];
    int treeChanged;                // +0xf6ec: a rewrite changed the tree
    int field_f0;
    int optPass;                    // +0xf6f4: the OptFuncExpr pass (1 or 2) while it runs, else 0
    int field_f8;
    unsigned char field_f6fc;       // +0xf6fc: cleared before each expression
    char field_f6fd[0x123f4 - 0xf6fd];
    int field_123f4;                // +0x123f4
};
extern __declspec(thread) ThreadState tls_0;

extern TupleType g_103e8200;        // the type of a 32-bit offset
extern unsigned g_103e81f0;         // a TupleType word

enum {
    OPADD = 0x52c,
};

Tuple *__fastcall OptLiftSrc(Tuple *t, Tuple *parent);
Tuple *__fastcall OptApplyIntArith(Tuple *t, TupleType type, Tuple *a, Tuple *b);
Tuple *__fastcall OptApplyFloatArith(Tuple *t, TupleType type, Tuple *a, Tuple *b);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long, long offset);
Tuple *__fastcall OptExpr(Tuple *t);
void __fastcall OptEliminateFloatIntrinCvts(Tuple *t);
int __fastcall InDPStubProcessing();
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);


// Operand kinds 1 and 2, a register or a variable, whose symbol has one defining tuple: a temporary of a tree.
#define OPT_IS_REG_OR_VAR(t) ((1 << (t)->kind) & ((1 << 1) | (1 << 2)))
#define OPT_IS_TREE_TEMP(t) (OPT_IS_REG_OR_VAR(t) && (t)->sym->definition)

#pragma optimize("t", on)
// @ 0x100aabd0 open 80% inline: the original has IsOpcodeCommutative, IsOpcodeUnary and IsOpcodeBinary inlined as jump tables (whole-program link); regalloc: it keeps parent in ebx, spills next in the integer loop and holds the TLS index in ebx over the float loop's calls; its class bit test uses and where ours uses test, it pushes ecx as Init's unused argument, re-reads c's value and the symbol's type at each use, stores the integer loop's TREE_CHANGED through the state at offset 8, and keeps the 0x7000, size and pass tests in the cold piece; frame: 4 bytes of padding (frame:align=pad)
Tuple *__fastcall OptConstFold(Tuple *t, Tuple *parent)
{
    if (Tuple::IsOpcodeCommutative(t->opcode)) {
        if ((1 << t->type.BaseType()) & 0x1e) {
            // Integer and pointer types: every integer constant is folded into the first one.
            Tuple *addr = 0;
            Tuple *c = 0;
            Tuple *next;
            for (Tuple *s = t->src; s; s = next) {
                next = s->next;
                if (s->kind == 7) {
                    if (c) {
                        if (OptApplyIntArith(t, t->type, c, s)) {
                            Tuple::RemoveSrc(t, s);
                            tls_0.treeChanged = 1;
                        }
                    } else
                        c = s;
                } else if (s->kind == 3 && t->opcode == OPADD)
                    addr = s;
            }
            // An address plus a constant becomes the address of the symbol at that offset.
            if (tls_0.optimizeExprs && addr && c && !(addr->sym->flags_a & 0x40)
                && addr->sym->offset + (long)c->value >= 0
                && ((addr->sym->type.bits & 0x1f000) == 0x6000 || (addr->sym->type.bits & 0x1f000) == 0x7000
                    || (long)c->value < (int)((unsigned short)addr->sym->type.bits & 0xfff) || tls_0.optPass > 0)
                && Tuple::FixIval(c->value, g_103e8200) == Tuple::FixIval(c->value, c->type)) {
                tagSYM *sym = addr->sym;    // read before the block type is built, as in the original
                TupleType type(TY_BLOCK, 0);
                addr->sym = SymMakeEquiv(sym, type, 0, (long)c->value);
                Tuple::RemoveSrc(t, c);
            }
        } else if (t->type.BaseType() == 5) {
            // Floating point: the same, as long as each fold succeeds.
            Tuple *c = 0;
            Tuple *next;
            for (Tuple *s = t->src; s; s = next) {
                next = s->next;
                if (s->kind == 8) {
                    if (c) {
                        c = OptApplyFloatArith(t, t->type, c, s);
                        if (c) {
                            Tuple::RemoveSrc(t, s);
                            tls_0.treeChanged = 1;
                        }
                    } else
                        c = s;
                }
            }
        }
        if (!t->src->next)
            t = OptLiftSrc(t, parent);
    } else if (Tuple::IsOpcodeUnary(t->opcode)) {
        Tuple *s = t->src;
        if (s->kind == 7) {
            if (OptApplyIntArith(t, t->type, s, 0)) {
                t = OptLiftSrc(t, parent);
                tls_0.treeChanged = 1;
            }
        } else if (s->kind == 8) {
            if (OptApplyFloatArith(t, t->type, s, 0)) {
                t = OptLiftSrc(t, parent);
                tls_0.treeChanged = 1;
            }
        }
    } else if (Tuple::IsOpcodeBinary(t->opcode)) {
        Tuple *s = t->src;
        if (s->kind == 7 && s->next->kind == 7) {
            if (OptApplyIntArith(t, t->type, s, s->next)) {
                Tuple::RemoveSrc(t, t->src->next);
                t = OptLiftSrc(t, parent);
                tls_0.treeChanged = 1;
            }
        } else if (s->kind == 8 && s->next->kind == 8) {
            if (OptApplyFloatArith(t, t->type, s, s->next)) {
                Tuple::RemoveSrc(t, t->src->next);
                t = OptLiftSrc(t, parent);
                tls_0.treeChanged = 1;
            }
        }
    }
    return t;
}

#pragma optimize("", on)
// @ 0x10162470 forced 0,1,2,8,9,10,12,11,3,4,5/6,7
Tuple *__fastcall OptInstrExpr(Tuple *t)
{
    tls_0.field_f6fc = 0;
    if (tls_0.optimizeExprs) {
        switch (t->kind) {
        case 18:
            if (!tls_0.field_123f4 && !InDPStubProcessing() && FPMOperationIsAllowed((FPMOperation)0x1f)
                && t->type.bits == g_103e81f0)
                OptEliminateFloatIntrinCvts(t);
            // fall through
        case 12: case 13: case 14: case 16: case 20:
            if (t->dst && OPT_IS_TREE_TEMP(t->dst))
                break;
            // fall through
        case 15: case 17: case 19:
            t = OptExpr(t);
            break;
        }
    }
    return t;
}
