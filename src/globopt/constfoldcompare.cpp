// build: /O2
// Folding a compare in a successor block whose outcome the branch at the end of this block already decides.
//
// The block ends in a conditional branch on a compare (0x53d).  Each successor is walked forward (through
// fall-through blocks and unconditional branches, up to ten jumps, past one copy 0x512 and past instructions
// that touch no operand the compare reads) to the first compare it executes.  When that compare tests the same
// operands (or the operands the copy came from), its branch is redirected to the side that is known to be taken.
// With copy propagation allowed, the successor's compare is rebuilt on fresh operands and folded when
// propagation turns both sides into constants.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                             // 3: a label
    char field_35[2];
    class Tuple *label;                             // the label's tuple
};
#pragma pack(pop)

struct tagSYM {
    char field_0[0x18];
    class Tuple *def;                               // the instruction that defines a temporary
    int field_1c;
    unsigned long number;                           // the bit of the symbol in the block sets
};

struct tagPROBEINFO;
struct tagBV;
struct tagLOOP;
struct tagGOPTLIST;

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char cc : 5;                           // the condition code of a branch
    unsigned char ccUnsigned : 1;
    unsigned char field_f : 2;
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned operandFlags;
    int field_20;
    union {
        tagSYM *sym;
        tagSYMBOL *symbol;
        struct {
            unsigned char field_24;
            unsigned char field_25;                 // what an instruction does to its operands
        };
    };
    union {
        tagPROBEINFO *probe;                        // of a branch
        struct tagBLOCK *labelBlock;                // of a label
        __int64 value;                              // of an integer constant
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    Tuple *condSetterList;

    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static int HasBranchLabel(Tuple *t);
    static void Free(Tuple *t);
};

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    struct tagBLOCK *source;
    struct tagBLOCK *destination;
};

struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[12];
    Tuple *marker;
    Tuple *last;
    char field_24[0x30];
    tagBV *availOut;
    char field_58[0x54];
    tagLOOP *loop;                                  // +0xac: what LgIsParentLoop is given
    char field_b0[8];
    int number;
};

struct tagFLOWGRAPH;
struct tagFUNC {
    void *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0xd8];
    unsigned flags;
};

enum POGOBRANCHSTATUS { POGO_BRANCH_UNKNOWN };

// The global optimiser's thread state: what this pass reads of it.
struct GoptThreadState {
    char field_0[0xdc50];
    unsigned long maxSuccessors;                    // +0xdc50: the most successors looked at
    char field_dc54[0xdd08 - 0xdc54];
    int field_dd08;                                 // +0xdd08
    char field_dd0c[0xde78 - 0xdd0c];
    tagGOPTLIST *deadBlocks;                        // +0xde78: blocks whose arcs the redirection left to delete
    char field_de7c[0x1073c - 0xde7c];
    int foldMode;                                   // +0x1073c: 1: no folding; 2: only branches the profile saw live
};
extern __declspec(thread) GoptThreadState tls_0;
extern TupleType g_103f3870;
extern const unsigned char TupCCInverse[];
extern const unsigned char TupCCReverse[];

unsigned char GoptCopyPropagation(Tuple *t);
int GoptIntCmpEval(__int64 a, __int64 b, int isUnsigned, unsigned type, unsigned char cc);
tagARC *GoptRedirectConstantCompareJump(tagFUNC *func, tagARC *arc, Tuple *use, int taken, tagBLOCK *dest,
                                        Tuple *copy);
tagGOPTLIST *GoptListPop(tagGOPTLIST *list, void **item);
void GoptDeleteFlowArc(tagBLOCK *src, tagBLOCK *dst, tagFUNC *func, int flag);
void FgCorrectDominatorsGraph(tagFLOWGRAPH *graph);
int LgIsParentLoop(tagLOOP *loop, tagLOOP *parent);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
POGOBRANCHSTATUS PogoGetBranchStatus(tagPROBEINFO *probe);
int PogoBranchStatusIsLive(POGOBRANCHSTATUS status);

// The original was linked knowing two of these: it keeps edx (the use) over GoptSideEffectsInRange, and pushes
// whatever ecx holds as GoptCompareSpecialCase's third argument, which that function never reads.  A `// build: ltcg`
// file with GoptSideEffectsInRange's body and a stand-in for the other gives both, but the rest of the function
// then comes out further from the original than this plain build.
int GoptSideEffectsInRange(Tuple *from, Tuple *to);
unsigned char GoptCompareSpecialCase(Tuple *t, __int64 *sa, __int64 *sb, unsigned __int64 *ua,
                                     unsigned __int64 *ub, unsigned char *isUnsigned);

// A branch that tests a condition (it has condition setters, or is one of the conditional opcodes).
static inline int IsCondBranch(Tuple *t)
{
    unsigned long op = t->opcode;
    return t->condSetterList || op == 0x54d
        || (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af);
}

// @ 0x101119f0 open 89%
void GoptConstantFoldCompareBlk(tagBLOCK *block, tagFUNC *func, int flag)
{
    if (tls_0.foldMode == 1)
        return;
    int special = 0;
    if (func->flags & 0x4000800)
        special = 1;
    int propagated = 0;
    int hasCmp = 0;
    Tuple *cmp;                                     // read only when hasCmp is set

    // The last instruction or label of the block.
    Tuple *t;
    for (t = block->last->prev; t; t = t->prev) {
        if (t->flags & 1)
            break;
        if (t->kind == 0x19) {
            t = 0;
            break;
        }
        if (t->kind == 0x1a)
            break;
    }
    if (t) {
        unsigned long op = t->opcode;
        if (op == 0x54d)
            return;
        if (t->kind == 0x11 && IsCondBranch(t)) {
            Tuple *label = t->src;
            if (label->kind == 4 && label->symbol->kind == 3 && label->symbol->label) {
                if (tls_0.foldMode == 2 && !PogoBranchStatusIsLive(PogoGetBranchStatus(t->probe)))
                    return;
                cmp = label->next->sym->def;
                if (cmp && cmp->opcode == 0x53d && cmp->src->kind != 6 && cmp->src->next->kind != 6)
                    hasCmp = 1;
            }
        }
        if (special) {
            // Only a block that ends in an assignment of a constant.
            if (op != 0x510) {
                if (op != 0x547)
                    return;
                t = t->prev;
                if (t->opcode != 0x510)
                    return;
            }
            if (t->dst->kind != 2 || ((1 << t->src->kind) & 0x180) == 0)
                return;
        }
    } else if (special)
        return;
    if (!hasCmp && !flag)
        return;

    unsigned count = 0;
    for (tagARC *next = block->outgoing; next && ++count <= tls_0.maxSuccessors; ) {
        tagARC *arc = next;
        next = arc->nextOut;
        tagBLOCK *dest = arc->destination;
        if (block->next == dest && !tls_0.field_dd08)
            continue;

        // Walk the successor to the first instruction that matters.
        Tuple *copy = 0;
        unsigned jumps = 0;
        Tuple *u = dest->marker;
        for (;;) {
            u = u->next;
            while (u && !(u->flags & 1) && u->kind != 0x19)
                u = u->next;
            if (!u || !(u->flags & 1)) {
                dest = dest->next;
                if (!dest)
                    break;
                u = dest->marker;
                continue;
            }
            if (u->kind == 0x11 && !IsCondBranch(u) && Tuple::HasBranchLabel(u) && !(u->flags & 8)) {
                u = u->src->symbol->label;
                dest = u->labelBlock;
                if (++jumps > 10)
                    break;
                continue;
            }
            if (u->opcode == 0x512) {
                if (copy)
                    break;
                copy = u;
                continue;
            }
            if (u->field_25 != 2 && u->field_25 != 1 && u->field_25 != 0x12)
                break;
        }
        if (!dest || !u || u->opcode != 0x53d)
            continue;
        if (dest->number <= block->number)
            continue;
        if (block->loop != dest->loop && (!block->loop || LgIsParentLoop(dest->loop, block->loop)))
            continue;

        Tuple *a = u->src;
        Tuple *b = a->next;
        if (special && (a->kind != 2 || ((1 << b->kind) & 0x180) == 0 || a->sym != t->dst->sym))
            continue;
        if (a->kind == 2 && (a->operandFlags & 0x100))
            continue;
        if (b->kind == 2 && (b->operandFlags & 0x100))
            continue;
        Tuple *use = Tuple::FindUseSym(u, u->dst->sym, 0);
        if (!use || GoptSideEffectsInRange(u, use) || use->kind == 0x10)
            continue;
        if (copy) {
            Tuple *d = copy->dst;
            if (((1 << d->kind) & 6) == 0 || !d->sym->field_1c || Tuple::CmpLeafs(d, u->src))
                continue;
            a = copy->src;
        }

        // The successor's compare and branch, rebuilt on their own.
        Tuple *tmp = Tuple::MakeTmpReg(g_103f3870);
        Tuple *newCmp = Tuple::MakeBinary(0x53d, u->type, tmp, a, b, 0, 0);
        tmp->sym->def = newCmp;
        Tuple *br = Tuple::MakeBranch(0x546, use->cc, use->src->symbol->label, newCmp->dst, newCmp, 0, 0);
        newCmp->next = br;
        br->prev = newCmp;
        br->ccUnsigned = use->ccUnsigned;

        if (flag && GoptCopyPropagation(newCmp)) {
            propagated = 1;
            __int64 sa, sb;
            unsigned __int64 ua, ub;
            unsigned char isUnsigned;
            int known = 1;
            if (!GoptCompareSpecialCase(newCmp, &sa, &sb, &ua, &ub, &isUnsigned)) {
                Tuple *s = newCmp->src;
                Tuple *s2 = s->next;
                if (s->kind != 7 || (s2 && s2->kind != 7))
                    known = 0;
                else {
                    sa = ua = s->value;             // sa is not read again; the original stores it too
                    ub = s2 ? s2->value : 0;
                    isUnsigned = (newCmp->type.bits & 0x1f000) == 0x1000;
                }
            }
            if (known) {
                unsigned char taken = GoptIntCmpEval(ua, ub, isUnsigned, (unsigned short)u->type.bits & 0xfff,
                                                     use->cc);
                next = GoptRedirectConstantCompareJump(func, arc, use, taken, dest, copy);
                Tuple::Free(newCmp);
                Tuple::Free(br);
                continue;
            }
        }
        if (!(propagated && copy && SbvTestBit(dest->availOut, copy->dst->sym->number))
            && hasCmp && !GoptSideEffectsInRange(cmp, t)) {
            // Does the successor's compare test what this block's compare tested?
            int same = 0;
            int ccUnsigned = br->ccUnsigned;
            unsigned char cc = br->cc;
            if (newCmp->type.bits == cmp->type.bits || cc == 1 || cc == 2) {
                if (!Tuple::CmpLeafs(newCmp->src, cmp->src) && !Tuple::CmpLeafs(newCmp->src->next, cmp->src->next))
                    same = 1;
                else if (!Tuple::CmpLeafs(newCmp->src, cmp->src->next)
                         && !Tuple::CmpLeafs(newCmp->src->next, cmp->src)) {
                    cc = TupCCReverse[cc];
                    same = 1;
                }
            }
            if (!same && copy) {
                if (!Tuple::CmpLeafs(u->src, cmp->src) && !Tuple::CmpLeafs(u->src->next, cmp->src->next))
                    same = 1;
                else if (!Tuple::CmpLeafs(u->src, cmp->src->next) && !Tuple::CmpLeafs(u->src->next, cmp->src)) {
                    cc = TupCCReverse[cc];
                    same = 1;
                }
            }
            if (tls_0.foldMode == 2 && !PogoBranchStatusIsLive(PogoGetBranchStatus(t->probe)))
                return;
            if (same) {
                unsigned char taken;
                int known = 1;
                if (cc == t->cc && ((u->type.bits & 0x1f000) != 0x5000 || cc == 2 || cc == 1
                                    || ccUnsigned == t->ccUnsigned))
                    taken = 1;
                else if (cc == TupCCInverse[t->cc] && ((u->type.bits & 0x1f000) != 0x5000 || cc == 2 || cc == 1
                                                       || ccUnsigned != t->ccUnsigned))
                    taken = 0;
                else
                    known = 0;
                if (known) {
                    // The arc leads to where the branch jumps when it starts with the branch's label.
                    Tuple *first = arc->destination->marker->next;
                    if (first->kind != 0x1a || t->src->symbol->label != first)
                        taken = !taken;
                    next = GoptRedirectConstantCompareJump(func, arc, use, taken, dest, 0);
                }
            }
        }
        Tuple::Free(newCmp);
        Tuple::Free(br);
    }

    if (tls_0.deadBlocks) {
        FgCorrectDominatorsGraph(func->graph);
        while (tls_0.deadBlocks) {
            tagBLOCK *dead;
            tls_0.deadBlocks = GoptListPop(tls_0.deadBlocks, (void **)&dead);
            GoptDeleteFlowArc(0, dead, func, 0);
        }
    }
}
