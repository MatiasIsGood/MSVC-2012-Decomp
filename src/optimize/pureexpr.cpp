// build: /O2 /Oy
// The optimizer of one pure expression tree (optimize.obj). OptExpr hands it a root whose operands may be temporaries
// that other pure trees define. OptPureExpr gives the root a temporary of its own, merges those trees into it, runs
// three rounds of rewrites over the merged tree, each until nothing changes, and gives the root its destination back.
//
// The profile inlined most of what this function calls: Tuple::MakeTmpReg, both Tuple::ReplaceDst calls,
// Tuple::AppendSrc, OptTree (rounds 1 and 2), OptCleanupHelper (round 3) and SymFree. All of them also stand out of
// line in the DLL, with callers that were never profiled, so the source calls them here.
enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    unsigned bits;              // bits 0..11: the size in bytes; bits 12..16: the base type (5: x87 float)
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple;

// The symbol behind a register or temporary operand.
struct tagSYM {
    char field_0[0xc];
    tagSYM *base;               // +0x0c: the base of its equivalence class; itself when it stands alone
    tagSYM *nextEquiv;          // +0x10: the next member of the class
    int field_14;
    Tuple *definition;          // +0x18: the single tuple that defines it, when it has one
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                // +0x04
    unsigned long opcode;       // +0x08
    unsigned char kind;         // +0x0c
    unsigned char flags;        // +0x0d: 1 for an instruction
    unsigned char field_e;
    unsigned char condition;
    TupleType type;             // +0x10
    int field_14;
    Tuple *prev;                // +0x18
    unsigned operandFlags;      // +0x1c
    unsigned short line;        // +0x20
    unsigned short field_22;
    union {
        tagSYM *sym;            // +0x24 of a leaf
        unsigned char mode;     // +0x24 of an instruction: 2 for a pure expression
    };
    tagSYM *reg;                // +0x28
    int field_2c;
    Tuple *src;                 // +0x30
    Tuple *dst;                 // +0x34
    // +0x38: bit 0 is set here on an unsigned add, sub or mul root, and on a merged tree whose value is narrowed to
    // its temporary's size and widened again by the root's convert.
    unsigned char field_38;

    TupleType &get_tupleType();
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static void TransferSrcs(Tuple *to, Tuple *from);
    static unsigned char IsOpcodeCommutative(unsigned long opcode);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void DetachInstrMemRefRegs(Tuple *t);
    static void Free(Tuple *t);
};

// The compiler's thread-local state, from the start of the thread's block, with the fields used here.
struct PureExprState {
    char field_0[0xf6ec];
    int changed;                // +0xf6ec: a rewrite changed the tree
    char field_f6f0[8];
    int round;                  // +0xf6f8: the round OptPureExpr is in, 1 to 3, else 0 (OptTree factors in round 2)
};
extern __declspec(thread) PureExprState tls_0;

__declspec(noreturn) void __cdecl fatal(int, ...);
void SymSetSyDef(tagSYM *sym, Tuple *t);
void SymFree(tagSYM *sym);
unsigned long MapOpcode(unsigned long opcode);
unsigned char FPMIsTupAssociative(unsigned long opcode);
void FactCanonSort(Tuple *t);
int OptEndOfPureExpr(Tuple *t, Tuple *use);
Tuple *OptBuildTree(Tuple *t);
Tuple *OptInsertConvert(Tuple *src, Tuple *parent, TupleType type);
Tuple *OptInsertUnary(unsigned long opcode, Tuple *src, Tuple *parent);
Tuple *OptBitfieldStores(Tuple *t, Tuple **dst);
Tuple *OptTree(Tuple *t, Tuple *parent);
Tuple *OptTdCanonTree(Tuple *t, Tuple *parent);
Tuple *OptCleanupHelper(Tuple *t, Tuple *parent, int address);
Tuple *OptFinalPeeps(Tuple *t, Tuple *parent);

enum {
    OPASSIGN = 0x510,
    OPCONVERT = 0x514,
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPSUB = 0x52d,
    OPMUL = 0x52e,
    OPCMP = 0x53d,
};

#define IS_REG(t)  ((1 << (t)->kind) & 0x6)     // kinds 1 and 2: register or temporary
#define IS_LEAF(t) ((1 << (t)->kind) & 0xffe)   // kinds 1 to 11
#define SIZE(t)    ((unsigned short)(t)->type.bits & 0xfff)

// The tuple that defines a temporary: every member of its equivalence class is told when it has more than one.
#define SET_DEFINITION(s, t) \
    if ((s)->base->nextEquiv) SymSetSyDef((s), (t)); else (s)->definition = (t)

// Whether the operands of an instruction all have its size (a leaf has none).
static inline int OperandsHaveItsSize(Tuple *t)
{
    if (t->flags & 1)
        for (Tuple *s = t->src; s; s = s->next)
            if (SIZE(s) != SIZE(t))
                return 0;
    return 1;
}

// The source file the fatal errors name.
#define OPTIMIZE_C L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\optimize.c"

// @ 0x100ab090 open 26% inline: the profile inlined Tuple::MakeTmpReg, both Tuple::ReplaceDst calls (with ReplaceAndUnlinkDst and GCSetPtrRefTuple), Tuple::AppendSrc, OptTree in rounds 1 and 2, OptCleanupHelper in round 3 (with FactUnary) and SymFree, about two thirds of the original's instructions, so a body that calls them stays under 30%; frame: the 8-aligned frame with ebp as frame pointer (c2force frame:align=on); conv: the linked call passes OptInsertUnary no opcode (conv dead=0); other: and where ours has test in the kind tests, the constant 1 kept in a register, the opcode read once and tested twice in the convert test; layout: the profile's block order and cold area
Tuple *OptPureExpr(Tuple *t, int address)
{
    // The root computes into a temporary of its own while it is optimised; its destination comes back at the end.
    Tuple *dst = Tuple::Copy(t->dst, MP_HEAP);
    unsigned short line = t->line;
    Tuple::ReplaceDst(t, t->dst, Tuple::MakeTmpReg(t->dst->type));
    SET_DEFINITION(t->dst->sym, t);

    int negate = 0;
    if ((t->type.bits & 0x1f000) == 0x2000) {
        switch (t->opcode) {
        case OPADD:
        case OPSUB:
        case OPMUL:
            t->field_38 |= 1;
            break;
        }
    }

    // Each operand that is a temporary of another pure tree is replaced by that tree, converted to the temporary's
    // type when the types differ. A subtraction becomes an addition whose operands after the first are negated, and
    // an operand with the root's own associative operator and type hands the root its operands.
    Tuple *src = t->src, *next;
    t->src = 0;
    for (; src; src = next) {
        next = src->next;
        src->operandFlags &= ~0x40;
        src->next = 0;
        if (IS_REG(src) && src->sym->definition) {
            Tuple *tree = src->sym->definition;
            if (tree->mode == 2 && !OptEndOfPureExpr(tree, src)) {
                tree = OptBuildTree(tree);
                if (tree != src
                    && ((t->opcode != OPCONVERT && t->type.bits != tree->type.bits)
                        || (t->opcode == OPCONVERT && !TupleType::EquivType(src->type, tree->type)))
                    && tree->opcode != OPCMP) {
                    unsigned short size = SIZE(src);
                    if (size < SIZE(tree) && t->opcode == OPCONVERT && SIZE(t) > size)
                        tree->field_38 |= 1;
                    tree = OptInsertConvert(tree, 0, src->type);
                }
                if (tree != src)
                    Tuple::Free(src);
                src = tree;
            }
        }
        switch (t->opcode) {
        case OPADD:
            if (negate) {
                src = OptInsertUnary(OPNEG, src, 0);
                negate = 0;
            }
            break;
        case OPSUB: {
            // Not for x87 floats, nor for vectors of up to 16 bytes.
            TupleType &type = t->get_tupleType();
            unsigned base = (type.bits >> 12) & 0x1f;
            if (!(base == 5 || (base == 0xc && (unsigned short)(type.bits & 0xfff) <= 0x10)
                  || (base == 0xd && (unsigned short)(type.bits & 0xfff) <= 0x10))) {
                t->opcode = MapOpcode(OPADD);
                negate = 1;
            }
            break;
        }
        }
        if (t->type.bits == src->type.bits && OperandsHaveItsSize(src)
            && ((t->type.bits & 0x1f000) == 0x5000
                ? t->opcode == src->opcode && FPMIsTupAssociative(src->opcode)
                : t->opcode == src->opcode && Tuple::IsOpcodeCommutative(src->opcode))) {
            Tuple::TransferSrcs(t, src);
            Tuple::Free(src);
        } else
            Tuple::AppendSrc(t, src);
    }
    if (t->opcode == OPASSIGN)
        OptBitfieldStores(t, &dst);

    // Round 1: OptTree sorts, peepholes and folds each node bottom up (it factors only compares in this round), then
    // the tree is put in its top-down canonical form; again while a rewrite changed something.
    tls_0.round = 1;
    int count = 0;
    do {
        if (++count > 1000)
            fatal(1, OPTIMIZE_C, 0x289);
        tls_0.changed = 0;
        t = OptTdCanonTree(OptTree(t, 0), 0);
    } while (tls_0.changed && !IS_LEAF(t));

    // Round 2: OptTree again, which now factors every node but an x87 one where the floating-point model forbids it.
    tls_0.round = 2;
    count = 0;
    while (!IS_LEAF(t)) {
        if (++count > 1000)
            fatal(1, OPTIMIZE_C, 0x29d);
        tls_0.changed = 0;
        t = OptTree(t, 0);
        if (!tls_0.changed)
            break;
    }

    // Round 3: the converts (lengthen and shorten, OptPushLengthConvert), negations, distributing, peepholes.
    tls_0.round = 3;
    count = 0;
    while (!IS_LEAF(t)) {
        if (++count > 1000)
            fatal(1, OPTIMIZE_C, 0x2b0);
        tls_0.changed = 0;
        t = OptCleanupHelper(t, 0, address);
        if (!tls_0.changed)
            break;
    }
    tls_0.round = 0;
    if (!IS_LEAF(t)) {
        t = OptFinalPeeps(t, 0);
        FactCanonSort(t);
    }

    if (IS_LEAF(t)) {
        // The tree came down to a leaf: an assignment of it to the destination takes its place.
        t = Tuple::MakeUnary(OPASSIGN, dst->type, dst, t, 0, 0);
        if (!IS_LEAF(t)) {
            Tuple::DetachInstrMemRefRegs(t);
            t->mode = 2;
        }
        t->line = line;
    } else {
        SymFree(t->dst->sym->base);
        Tuple::ReplaceDst(t, t->dst, dst);
    }
    if (IS_REG(dst) && dst->sym->definition) {
        tagSYM *sym = dst->sym;
        SET_DEFINITION(sym, t);
    }
    return t;
}
