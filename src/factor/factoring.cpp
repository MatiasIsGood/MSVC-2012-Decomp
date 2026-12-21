// build: ltcg
// factor.obj: pulling a common factor out of the operands of a sum, a logical operation or a compare, and the merge
// that builds the factored node. The whole-program link is needed for Factoring's calls: the original drops
// FactXor's unread second argument, pushes ecx for FactIsCandidate's unread third one and counts on FactIsCandidate
// leaving ecx and edx, and MapOpcode ecx, alone; those callees have bodies below.
class TupleType {
public:
    unsigned bits;                  // bits 12..16: the base type (1: signed integer)
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM;

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;            // +0x0d
    unsigned char field_e;
    unsigned char condition;        // +0x0f: of a branch, its condition code in the low five bits
    TupleType type;                 // +0x10
    char field_14[0x10];
    union {
        tagSYM *sym;                // +0x24 of a leaf
        unsigned char mode;         // +0x24 of an instruction: 2 a pure expression
    };
    __int64 ival;                   // +0x28 of an integer constant
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    int field_38;
    unsigned char field_3c;         // +0x3c: read as the condition code of the tuple that uses a compare

    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *InsertAfterLeaf(Tuple *instr, Tuple *after, Tuple *leaf);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpCompare(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                 void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpReg(TupleType type);
    static void DetachInstrMemRefRegs(Tuple *t);
    static void CopyDebugTags(Tuple *to, Tuple *from);
    static __int64 FixIval(__int64 value, TupleType type);
    static void Free(Tuple *t);
};

enum {
    OPNOP = 0x4f6,                  // a no-op: the factoring looks through it to its operand
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x533,
    OPSHR = 0x537,
    OPCMP = 0x53d,
};

#define IS_LEAF(t) ((1 << (t)->kind) & 0xffe)   // kinds 1 to 11

struct tagMOD {
    char field_0[0x364];
    unsigned char vex;              // +0x364
};

// The compiler's thread-local state, with the fields used here. The one-file link places this definition at offset 0
// of the thread's block, as the state starts in the original.
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;                 // +0x850: MapOpcode's
    char field_854[0xf6e8 - 0x854];
    Tuple *statement;               // +0xf6e8: the branch or return whose operand tree is optimised, else 0
    char field_f6ec[8];
    int pass;                       // +0xf6f4: the OptFuncExpr pass (1 or 2)
};
__declspec(thread) ThreadState tls_0;
extern const int Vex_Opcodes[];

Tuple *FactGetCommonFactor(Tuple *a, Tuple *b, unsigned long opcode);
Tuple *FactGetRem(Tuple *operand, Tuple *factor, unsigned long opcode, unsigned long wrapper);
int FactConst(Tuple *t, unsigned long opcode, unsigned long wrapper);
int FactVar(Tuple *t, unsigned long opcode, unsigned long wrapper);
int FactPullMaskUp(Tuple *expr, __int64 *mask);
void FactCanonSort(Tuple *t);
Tuple *OptConstFold(Tuple *t, Tuple *parent);
Tuple *OptPeeps(Tuple *t, Tuple *parent);
int OptShlToMul(Tuple *t);
int OptDistrib(Tuple **pt, unsigned long opcode, Tuple *parent);
__int64 OptAndMask(Tuple *t);
void SymSetSyDef(tagSYM *sym, Tuple *def);

// The body of src/factor/candidate.cpp: it leaves ecx and edx alone and does not read its third argument. Not
// noinline: the profile inlined it at Factoring's two compare tests (c2force `inline ... #5 yes`, `#6 yes`).
int FactIsCandidate(Tuple *t, unsigned long opcode, unsigned long flags)
{
    for (Tuple *e = t->src; e; e = e->next) {
        if (e->opcode == 0x4f6)
            e = e->src;
        if (e->opcode == opcode)
            return 1;
    }
    return 0;
}

// The body of src/tuple/builder_symbols.cpp: it leaves ecx alone.
__declspec(noinline) unsigned long MapOpcode(unsigned long opcode)
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    if (state->module->vex && opcode - 1 <= 0x4f3)
        return Vex_Opcodes[opcode];
    return opcode;
}

// A stand-in for FactXor (0x100af650), which starts by pulling the masks of both operands up through their shifts
// and never reads its second argument.
__declspec(noinline) int FactXor(Tuple *expr, Tuple *parent)
{
    __int64 left, right;
    return FactPullMaskUp(expr->src, &left) + FactPullMaskUp(expr->src->next, &right);
}

// Merges two operands a and b of expr that share a factor (a * x and a * y in a sum, x >> k and y >> k in a compare)
// into one: the remainders are combined with expr's own operator and folded, multiplied by the factor (the factor
// second for a shift, whose count it is, else first) and put at the head of expr's operands.
// @ 0x1004d1a0 open 91% regalloc: the original keeps the constant 1 of both kind tests in ebx and the combined remainder in b's stack slot; frame: padding (frame align pad); other: and where ours has test; layout: the compare and shift arms placed after the return
void FactMergeFact(Tuple *expr, Tuple *a, Tuple *b, unsigned long opcode, unsigned long wrapper)
{
    Tuple *factor = FactGetCommonFactor(a, b, opcode);
    Tuple::UnlinkSrc(expr, a);
    Tuple::UnlinkSrc(expr, b);
    Tuple *remA = FactGetRem(a, factor, opcode, wrapper);
    Tuple *remB = FactGetRem(b, factor, opcode, wrapper);
    Tuple *rest;
    if (expr->opcode == OPCMP)
        rest = Tuple::MakeTmpCompare(OPCMP, expr->type, remA, remB, 0, 0);
    else
        rest = Tuple::MakeTmpBinary(expr->opcode, expr->type, remA, remB, 0, 0);
    if (!IS_LEAF(rest)) {
        Tuple::DetachInstrMemRefRegs(rest);
        rest->mode = 2;
    }
    rest = OptConstFold(rest, 0);
    Tuple *product;
    if (opcode == OPSHR || opcode == OPSHL)
        product = Tuple::MakeTmpBinary(opcode, expr->type, rest, factor, 0, 0);
    else
        product = Tuple::MakeTmpBinary(opcode, expr->type, factor, rest, 0, 0);
    if (!IS_LEAF(product)) {
        Tuple::DetachInstrMemRefRegs(product);
        product->mode = 2;
    }
    Tuple::CopyDebugTags(product, expr);
    product->next = expr->src;
    expr->src = product;
}

// Factors expr, a node of the tree OptPeeps works on (parent is the node above it, or 0), and returns the new node.
// A sum factors over products (shifts by a constant become products first), an and over ors, an or or a xor over
// ands, and the three of them over shifts by the same amount. In the second pass a compare whose condition is taken
// from parent or from the branch drops a common shift for a mask, (x >> k) == (y >> k) becoming
// (x & m) == (y & m), and for == or != turns (x & k) == (y & k) into ((x ^ y) & k) == 0.
// @ 0x100ae870 open 87% inline: the profile inlined FactIsCandidate at the two compare tests (c2force inline #5 and #6 yes gives the original's two loops); regalloc: the original keeps parent in ebx, the zero in esi and the shift in a stack slot, where ours spills parent and keeps 0x530 in ebx (prio parent first and reg parent ebx give it the register back); layout: the profile's block order, with one FactXor call that the add and the or/xor arms share
Tuple *Factoring(Tuple *expr, Tuple *parent)
{
    switch (expr->opcode) {
    case OPADD:
        for (Tuple *s = expr->src; s; s = s->next)
            if (s->opcode == OPSHL && OptShlToMul(s))
                FactCanonSort(s);
        if (FactVar(expr, OPMUL, OPNEG) || FactXor(expr, parent))
            return OptPeeps(expr, parent);
        break;
    case OPAND:
        if (FactVar(expr, OPOR, OPNOP)
            || FactIsCandidate(expr, OPSHL, OPNOP) && FactVar(expr, OPSHL, OPNOP)
            || FactIsCandidate(expr, OPSHR, OPNOP) && FactVar(expr, OPSHR, OPNOP))
            return OptPeeps(expr, parent);
        break;
    case OPOR:
    case OPXOR:
        if (FactVar(expr, OPAND, OPNOP)
            || FactIsCandidate(expr, OPSHL, OPNOP) && FactVar(expr, OPSHL, OPNOP)
            || FactIsCandidate(expr, OPSHR, OPNOP) && FactVar(expr, OPSHR, OPNOP)
            || tls_0.pass == 2 && FactXor(expr, parent))
            return OptPeeps(expr, parent);
        break;
    case OPCMP: {
        if (tls_0.pass != 2)
            break;
        unsigned char cc = parent ? parent->field_3c : tls_0.statement->condition & 0x1f;
        // A left shift keeps the order of signed values only for == and != (condition codes 1 and 2).
        if (FactIsCandidate(expr, OPSHR, OPNOP) && FactConst(expr, OPSHR, OPNOP)
            || ((expr->type.bits & 0x1f000) != 0x1000 || cc == 2 || cc == 1)
               && FactIsCandidate(expr, OPSHL, OPNOP) && FactConst(expr, OPSHL, OPNOP)) {
            // expr's operand is now (x cmp y) shift k: expr takes x and y back, and the shift, made an and with
            // the mask of the bits it keeps, takes expr's place and is distributed over its operands.
            if (expr->src->next) {
                Tuple::Free(expr->src->next);
                expr->src->next = 0;
            }
            Tuple *shift = expr->src;
            Tuple *t = shift->src;              // the merged compare; then the node returned
            expr->src = t->src;
            t->src = 0;
            if (parent) {
                Tuple::InsertAfterLeaf(parent, expr, shift);
                Tuple::UnlinkSrc(parent, expr);
            }
            Tuple::ReplaceSrc(shift, t, expr);
            shift->src->next->ival = Tuple::FixIval(OptAndMask(shift), shift->type);
            t = shift;
            shift->src->next->type = shift->type;
            shift->opcode = MapOpcode(OPAND);
            OptDistrib(&t, OPCMP, parent);
            return t;
        }
        if ((cc == 1 || cc == 2) && expr->src->opcode == OPAND && expr->src->next->opcode == OPAND
            && FactConst(expr, OPAND, OPNOP)) {
            // expr's operand is now k & (x cmp y): the inner compare becomes x ^ y, and expr compares with 0.
            Tuple::AppendSrc(expr, Tuple::MakeIntConst(expr->type, 0));
            Tuple *x = expr->src->src->next;
            x->opcode = MapOpcode(OPXOR);
            Tuple::ReplaceDst(x, x->dst, Tuple::MakeTmpReg(x->type));
            SymSetSyDef(x->dst->sym, x);
        }
        break;
    }
    }
    return expr;
}
