// build: /O2 /Oy
// The per-tree driver of the expression optimizer (optimize.obj). OptFuncExpr hands it every expression root, in both
// of its passes; opeq, SSA constant propagation, OptInstrExpr, Lur and BuildQuestion call it too.
//
// A root is either kept as it stands (calls, intrinsics, branches, anything with a side effect: its operand trees are
// optimised one by one through OptExpr2) or treated as a pure expression: its single-definition operands are merged
// into one tree by OptPureExpr, which canonicalises (OptTdCanonTree), folds constants (OptConstFold), factors and
// peepholes it. Either way OptLeftWeightTree then weighs the tree and sorts the operands of its commutative operators,
// and OptRebuildTuples makes tuples of it again.
class TupleType {
public:
    unsigned bits;                  // bits 12..16: the base type (5: x87 float); bits 0..11: the size in bytes
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct tagSYM;

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;            // +0x0d: 1 for an instruction
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // +0x10
    int field_14;
    Tuple *prev;                    // +0x18
    unsigned operandFlags;          // +0x1c: 0x80 an operand read as an address (OptExpr2's second argument)
    unsigned short line;
    unsigned short field_22;
    union {
        tagSYM *sym;                // +0x24 of a leaf
        unsigned char mode;         // +0x24 of an instruction: 1 kept as it stands, 2 a pure expression
    };
    tagSYM *reg;                    // +0x28 of a leaf: the register it was given
    int field_2c;
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    int field_38;
    Tuple *field_3c;                // +0x3c: of a branch, its condition setters; of OPINSTRLIST, the instructions

    static void Unlink(Tuple *t);
    static void DetachInstrMemRefRegs(Tuple *t);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *FindUse(Tuple *t, Tuple **leaf);
    static Tuple *GetListTail(Tuple *t);
    static void Free(Tuple *t);
};

// The symbol behind a register or temporary leaf.
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;             // +0x08: 3 for a temporary
    char field_9[3];
    tagSYM *base;                   // +0x0c: the symbol this one is part of; itself when it stands alone
    int field_10;
    int field_14;
    Tuple *definition;              // +0x18: the one tuple that defines it, when it has only one
    char field_1c[0xc];
    long offset;                    // +0x28
};

// The compiler's thread-local state, from the start of the thread's block, with the fields used here.
struct OptState {
    char field_0[0xf6e4];
    Tuple *insertPoint;             // +0xf6e4: the tuple that followed the statement before it was unlinked
    Tuple *statement;               // +0xf6e8: the return or branch whose operand tree is optimised, else 0
    char field_f6ec[0x11];
    unsigned char isDouble;         // +0xf6fd: the tree computes an x87 value of 8 bytes or more
    char field_f6fe[0x123f4 - 0xf6fe];
    int field_123f4;                // when set, a float paren keeps its convert
};
extern __declspec(thread) OptState tls_0;
extern unsigned g_103e81f0;         // a TupleType word: the type of a float paren that OptPopParenConvert may pop

Tuple *__fastcall OptExpr(Tuple *t);
Tuple *__fastcall OptExpr2(Tuple *t, int address);
Tuple *__fastcall OptPureExpr(Tuple *t, int address);
int __fastcall OptEndOfPureExpr(Tuple *t, Tuple *use);
void __fastcall OptFindPureExpr(Tuple *t);
Tuple *__fastcall OptLeftWeightTree(Tuple *t);
Tuple *__fastcall OptRebuildTuples(Tuple *t);
Tuple *__fastcall OptZapDummyAssign(Tuple *t, Tuple *parent);
Tuple *__fastcall OptPopParenConvert(Tuple *t);

enum {
    OPASSIGN = 0x510,
    OPLOAD = 0x512,
    OPPAREN = 0x517,
    OPRET = 0x528,                  // the return: its operand is the value returned
    OPCBRANCH = 0x546,              // a branch on a value: the value is its second operand
    OPINSTRLIST = 0x58d,            // an instruction list (IsInstructionList); 0x58e is one of its instructions
};

#define IS_REG(t)  ((1 << (t)->kind) & 0x6)     // kinds 1 and 2: register or temporary
#define IS_MEM(t)  ((1 << (t)->kind) & 0x60)    // kinds 5 and 6: memory through a base and an index
#define IS_LEAF(t) ((1 << (t)->kind) & 0xffe)   // kinds 1 to 11
#define HAS_DEF(t) (IS_REG(t) && (t)->sym->definition)

// A branch on a condition: with condition setters, or one of the compare-and-branch opcodes.
#define IS_COND_BRANCH(t) ((t)->kind == 0x11 && ((t)->field_3c || (t)->opcode == 0x54d \
    || ((t)->opcode > 0x5bb && (t)->opcode < 0x71d && (t)->opcode != 0x627 && (t)->opcode != 0x63f \
        && (t)->opcode != 0x6ae && (t)->opcode != 0x6af)))

// @ 0x100a76a0 open 59% inline: the profile inlined OptEndOfPureExpr(t, 0) (the copy keeps that function's opcode switch, every case of which now leads to the same place, as the result goes unused) and both Tuple::Unlink calls; a scratch build with those two bodies inlined comes to 78%; frame: the original has the 8-aligned frame with ebp as frame pointer (c2force frame:align=on); other: and where ours has test, 1 << kind computed again for each test, definitions compared in memory and read again; layout: the profile's block order, range tests peeled off both switches and copied epilogues; the 45-byte cold piece data/functions.csv gives it (0x102e08fc) belongs to VECT_CgMdUseReciprocal
Tuple *__fastcall OptExpr(Tuple *t)
{
    // Whether the tree computes a double: for a conditional branch, the value it tests decides.
    Tuple *typed = t;
    tls_0.isDouble = 0;
    if (IS_COND_BRANCH(t) && t->src->next && HAS_DEF(t->src->next))
        typed = t->src->next->sym->definition;
    // The size is read from the low 16-bit word of the type, as OptEndOfPureExpr reads it.
    if ((typed->type.bits & 0x1f000) == 0x5000 && ((unsigned short)typed->type.bits & 0xfff) >= 8)
        tls_0.isDouble = 1;

    // A return or a branch is optimised through the tree of its value.
    int address = 0;
    switch (t->opcode) {
    case OPRET:
        if (t->src->kind == 6) {
            if (!HAS_DEF(t->src->src))
                return t;
            tls_0.statement = t;
            address = 1;
            t = t->src->src->sym->definition;
        } else {
            if (!HAS_DEF(t->src))
                return t;
            tls_0.statement = t;
            t = t->src->sym->definition;
        }
        break;
    case OPCBRANCH:
        tls_0.statement = t;
        t = t->src->next->sym->definition;
        break;
    case OPINSTRLIST: {
        Tuple *s;
        if (t->field_3c) {
            Tuple *p;
            for (p = Tuple::GetListTail(t->field_3c); p; p = p->prev)
                if ((p->flags & 1) && p->opcode == 0x58e)
                    break;
            s = p->src;
        } else {
            s = t->src;
        }
        if (HAS_DEF(s))
            OptExpr(s->sym->definition);
        return t;
    }
    default:
        tls_0.statement = 0;
        break;
    }

    if (!t->src)
        return t;
    tls_0.insertPoint = t->next;
    switch (t->kind) {
    case 13: case 14: case 15: case 17: case 18: case 19: case 20:
        t->mode = 1;
        break;
    default:
        if (t->opcode == OPASSIGN && (t->type.BaseType() == 6 || t->type.BaseType() == 7))
            t->mode = 1;
        else
            OptEndOfPureExpr(t, 0);         // sets the mode; what it returns does not matter here
        break;
    }

    Tuple *s, *next;
    if (t->mode == 1) {
        Tuple::Unlink(t);
        for (s = t->src; s; s = s->next)
            if (HAS_DEF(s))
                OptExpr2(s->sym->definition, (s->operandFlags >> 7) & 1);
        Tuple::DetachInstrMemRefRegs(t);
    } else {
        for (s = t->src; s; s = s->next) {
            if (s->operandFlags & 0x80)
                continue;
            if (HAS_DEF(s)) {
                Tuple *def = s->sym->definition;
                if (OptEndOfPureExpr(def, s))
                    OptExpr2(def, (s->operandFlags >> 7) & 1);
                else
                    OptFindPureExpr(def);
            } else if (IS_MEM(s)) {
                if (s->dst && HAS_DEF(s->dst))
                    OptExpr2(s->dst->sym->definition, 1);
                if (s->src && HAS_DEF(s->src))
                    OptExpr2(s->src->sym->definition, 1);
            }
        }
        Tuple::Unlink(t);
        for (s = t->dst; s; s = s->next)
            if (IS_MEM(s))
                s->operandFlags |= 0x8000;
        // Address-only leaves leave the operand list.
        Tuple *prev = 0;
        for (s = t->src; s; s = next) {
            next = s->next;
            if (IS_MEM(s))
                s->operandFlags |= 0x8000;
            if (IS_LEAF(s) && (s->operandFlags & 0x80)) {
                prev->next = next;
                s->next = 0;
            } else {
                prev = s;
            }
        }
        for (s = t->dst; s; s = next) {
            next = s->next;
            if (IS_MEM(s) && s->src && HAS_DEF(s->src)) {
                Tuple *base = OptExpr2(s->src->sym->definition, 1);
                if (base->opcode == OPASSIGN || base->opcode == OPLOAD) {
                    Tuple *leaf = OptZapDummyAssign(s, 0);
                    if (leaf != s)
                        Tuple::ReplaceDst(t, s, leaf);
                }
            }
        }
        t = OptPureExpr(t, address);
        if (t->opcode == OPPAREN && t->type.bits == g_103e81f0 && !tls_0.field_123f4)
            t = OptPopParenConvert(t);
    }

    Tuple *r = OptRebuildTuples(OptLeftWeightTree(t));
    if (IS_LEAF(r)) {
        // The tree came back as a temporary: its use takes the leaf's register and the leaf goes.
        Tuple *def = r->sym->definition;
        Tuple *use = 0;
        Tuple::FindUse(def, &use);
        use->reg = r->reg;
        Tuple::Free(r);
        return def;
    }
    return r;
}
