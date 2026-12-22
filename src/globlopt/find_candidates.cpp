// Collecting the tuples (or induction variables) of a loop that one of the loop optimisations may work on.
// The kind selects the optimisation; the result is the candidate list.
struct tagSYM;
struct tagBV;
struct tagLOOP;
struct tagBLOCK;
struct tagSBVNEXTPOS { int field_0[4]; };

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
    int IsCompatibleWith(TupleType other) const;
};

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    unsigned operandFlags;      // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    union {
        tagSYM *sym;            // 0x24
        struct {
            unsigned char field_24;
            unsigned char cseState; // 0x25
        };
    };
    union {
        struct {
            unsigned field_28;  // 0x28
            unsigned field_2c;  // 0x2c
        };
        __int64 value;          // 0x28  (integer constant)
    };
    Tuple *src;                 // 0x30  (memory operand: base register)
    Tuple *dst;                 // 0x34
    char field_38[0x10];
    unsigned short intrinNum;   // 0x48

    static void __fastcall Free(Tuple *t);
    static void __fastcall SwapSrcs(Tuple *t);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char a);
    static Tuple *__fastcall FindSrcSym(Tuple *t, tagSYM *sym);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

__forceinline int IsSymLeaf(Tuple *t) { int mask = (1 << t->kind) & 6; if (!mask) return 0; return mask; }
__forceinline int IsValueType(const TupleType &t) { int mask = (1 << t.BaseType()) & 0x1e; if (!mask) return 0; return mask; }

struct tagGOPTLIST {
    tagGOPTLIST *next;
    void *item;
};

struct tagBV { void *first; };

// The hash entry that describes how an induction variable is computed.
struct IVDef {
    void *field_0;
    unsigned long opcode;       // 0x04
    TupleType type;             // 0x08
    Tuple *operand;             // 0x0c
};

struct tagSYM {
    TupleType type;             // 0x00
    char field_4[0x14];
    void *field_18;             // 0x18
    IVDef *ivDef;               // 0x1c
    unsigned long number;       // 0x20
    char field_24[0x16];
    unsigned char flags3a;      // 0x3a
    char field_3b[9];
    tagGOPTLIST *derived;       // 0x44  (of tagSYM)
    char field_48[0x14];
    tagGOPTLIST *defs;          // 0x5c  (of Tuple)
    tagGOPTLIST *uses;          // 0x60
};

struct tagEDGE {
    tagEDGE *next;
    void *field_4;
    void *field_8;
    tagBLOCK *block;            // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    char field_4[8];
    tagEDGE *successors;        // 0x0c
    char field_10[0xc];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
    char field_24[8];
    tagBV *field_2c;            // 0x2c
    tagBV *field_30;            // 0x30
    char field_34[0x20];
    tagBV *field_54;            // 0x54
    char field_58[0x54];
    tagLOOP *loop;              // 0xac
};

struct tagLOOP {
    char field_0[0x10];
    tagBLOCK *preheader;        // 0x10
    tagBLOCK *head;             // 0x14
    tagBLOCK *tail;             // 0x18
    char field_1c[0x10];
    Tuple *field_2c;            // 0x2c
};

extern __declspec(thread) tagBV *tls_dd8c;
extern __declspec(thread) tagBV *tls_de1c;
extern __declspec(thread) tagBV *tls_dda4;
extern __declspec(thread) tagGOPTLIST *tls_ddc0;
extern __declspec(thread) int tls_123f4;
extern const TupleType g_103e78fc;

unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
void __fastcall LoptAddCandidate(Tuple *t);
Tuple *__fastcall LoptGetCandidate();
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
unsigned char __fastcall LoptIsInductionVariableSafe(Tuple *t);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
unsigned char __fastcall LoptIsLengthened(Tuple *t);
unsigned char __fastcall LoptIsLoopLiveIn(Tuple *t);
unsigned char __fastcall LoptIsLoopLiveOut(Tuple *t);
unsigned char __fastcall LoptHasNonBasicIncrement(Tuple *t);
unsigned char __fastcall LoptCanWidenInductionVariable(Tuple *t);
unsigned char __fastcall GCAddIsInteriorPointer(Tuple *t);
unsigned char __fastcall GoptInstrDominates(Tuple *a, Tuple *b);
int __fastcall LoptSymIsBadSRCandidateMul(tagSYM *sym);
int __fastcall LoptSrcIsBadSRCandidateMul(Tuple *t);
Tuple *__fastcall LoptGetInitValue(Tuple *t, tagLOOP *loop);
Tuple *__fastcall LoptGetSubsumeInfo(Tuple *t, tagLOOP *loop);
Tuple *__fastcall LoptGetArg(int n, Tuple *call);
Tuple *__fastcall LoptFindSymSet(Tuple *t);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// Mark an add or subtract followed by the copy back into its own operand: the pair needs no work.
__forceinline void MarkIncrementCopies(tagSBVNEXTPOS *pos)
{
    for (unsigned long key = SbvNextEx(tls_dd8c, pos); key != -1; key = SbvNextEx(0, pos)) {
        tagSYM *sym = SymKeyToSym(key);
        for (tagGOPTLIST *node = sym->defs; node; node = node->next) {
            Tuple *copy = (Tuple *)node->item;
            if (copy->opcode == 0x510 && copy->cseState != 0xe
                && (copy->prev->opcode == 0x52c || copy->prev->opcode == 0x52d)
                && !Tuple::CmpLeafs(copy->src, copy->prev->dst)
                && !Tuple::CmpLeafs(copy->dst, copy->prev->src)) {
                copy->cseState = 4;
                copy->prev->cseState = 4;
            }
        }
    }
}

// @ 0x1010e7f0 open 93% layout: the profile's block order (case blocks, shared tails and the cold tls_123f4 exit) and registers
tagGOPTLIST *__fastcall LoptFindCandidates(tagLOOP *loop, int kind)
{
    if (!tls_dd8c->first)
        return 0;

    tagSBVNEXTPOS pos;
    switch (kind) {
    case 4: {
        // induction variables: give each one that needs it a copy in the preheader
        tagBLOCK *preheader = loop->preheader;
        Tuple *where = preheader->first->next;
        for (unsigned long key = SbvNextEx(tls_dd8c, &pos); key != -1; key = SbvNextEx(0, &pos)) {
            tagSYM *sym = SymKeyToSym(key);
            if (!SbvTestBit(preheader->field_2c, key))
                continue;
            tagGOPTLIST *node;
            for (node = sym->derived; node; node = node->next) {
                tagSYM *other = (tagSYM *)node->item;
                IVDef *def = other->ivDef;
                if (SbvTestBit(preheader->field_54, other->number)) {
                    Tuple *a = def->operand->next;
                    if (IsSymLeaf(a) && a->sym->field_18)
                        continue;
                    Tuple *copy = Tuple::MakeUnary(0x510, def->type, def->operand, def->operand->next,
                                                   Tuple::InsertBefore, where);
                    copy->cseState = 9;
                    break;
                }
            }
            if (!node && SbvTestBit(preheader->field_30, key)) {
                Tuple *t = Tuple::MakeSym(0x4fc, sym->type, sym);
                Tuple *copy = Tuple::MakeUnary(0x510, t->type, t, t, Tuple::InsertBefore, where);
                copy->cseState = 0x10;
            }
        }
        MarkIncrementCopies(&pos);
        for (Tuple *t = preheader->first->next; t != preheader->last; t = t->next) {
            if (t->opcode == 0x510 && t->cseState != 1) {
                if (tls_123f4 && t->src->kind == 3)
                    break;
                if (LoptIsInductionVariable(t->dst)) {
                    tagGOPTLIST *defs = t->dst->sym->defs;
                    if (defs && !defs->next && ((Tuple *)defs->item)->opcode == 0x510
                        && ((Tuple *)defs->item)->cseState == 4)
                        LoptAddCandidate(t);
                }
            }
        }
        break;
    }
    case 1: {
        // strength reduction: additions and multiplications of an induction variable
        for (tagBLOCK *block = loop->head; block != loop->tail->next; block = block->next) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (t->cseState == 4)
                    t->cseState = 0;
            }
        }
        MarkIncrementCopies(&pos);
        for (tagBLOCK *block = loop->head; block != loop->tail->next; block = block->next) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                unsigned char state = t->cseState;
                if (state == 1 || state == 2 || state == 0x12)
                    continue;
                unsigned char flags = t->flags;
                if (flags & 0x40)
                    break;
                if (!IsValueType(t->type))
                    continue;
                switch (t->opcode) {
                case 0x52d:
                    if (t->type.BaseType() == 2 && LoptIsLengthened(t->dst)) {
                        Tuple *init = LoptGetInitValue(t->src, loop);
                        if (init->kind != 7 || t->src->next->kind != 7 || init->value < t->src->next->value) {
                            Tuple::Free(init);
                            continue;
                        }
                        Tuple::Free(init);
                    }
                    // fall through
                case 0x52c: {
                    Tuple *x = t->src;
                    if (!(LoptIsInductionVariableSafe(x) && LoptIsRegionConstant(x->next))) {
                        if (t->opcode != 0x52c || !LoptIsRegionConstant(x)
                            || !LoptIsInductionVariableSafe(x->next))
                            continue;
                        Tuple::SwapSrcs(t);
                    }
                    if (GCAddIsInteriorPointer(t) || t->cseState == 4)
                        continue;
                    x = t->src;
                    if (LoptHasNonBasicIncrement(x) || !LoptIsLoopLiveIn(x))
                        continue;
                    if (!t->src->sym->type.IsCompatibleWith(x->type))
                        continue;
                    break;
                }
                case 0x52e: {
                    Tuple *x = t->src;
                    if (LoptIsInductionVariableSafe(x) && LoptIsRegionConstant(x->next)) {
                        if (LoptSymIsBadSRCandidateMul(x->sym))
                            continue;
                        x = t->src;
                        if (LoptSrcIsBadSRCandidateMul(x))
                            continue;
                        if (SbvTestBit(tls_de1c, x->sym->number) || SbvTestBit(tls_de1c, t->dst->sym->number))
                            continue;
                    } else if (LoptIsRegionConstant(x) && LoptIsInductionVariableSafe(x->next)) {
                        if (LoptSymIsBadSRCandidateMul(x->next->sym))
                            continue;
                        x = t->src;
                        if (LoptSrcIsBadSRCandidateMul(x->next))
                            continue;
                        if (SbvTestBit(tls_de1c, x->next->sym->number)
                            || SbvTestBit(tls_de1c, t->dst->sym->number))
                            continue;
                        Tuple::SwapSrcs(t);
                    } else {
                        continue;
                    }
                    break;
                }
                case 0x514: {
                    if ((unsigned short)(t->type.bits & 0xfff) != 8)
                        continue;
                    Tuple *x = t->src;
                    if (!LoptIsInductionVariableSafe(x) || !LoptCanWidenInductionVariable(x))
                        continue;
                    if (TupleType::EquivType(t->type, g_103e78fc)) {
                        tagSYM *sym = x->sym;
                        if (((x->type.bits & 0x1f000) == 0x2000 && !(flags & 4))
                            || ((x->type.bits & 0x1f000) == 0x1000 && (sym->type.bits & 0x1f000) == 0x2000)) {
                            SbvClrBit(tls_dda4, sym->number);
                            continue;
                        }
                    }
                    break;
                }
                default:
                    continue;
                }
                LoptAddCandidate(t);
                t->flags |= 0x40;
            }
        }
        break;
    }
    case 2: {
        // linear function test replacement: comparisons of an induction variable that leave the loop
        for (tagBLOCK *block = loop->head; block != loop->tail->next; block = block->next) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (t->opcode != 0x53d || !IsValueType(t->type))
                    continue;
                if (!(LoptIsInductionVariable(t->src) && LoptIsRegionConstant(t->src->next))
                    && !(LoptIsRegionConstant(t->src) && LoptIsInductionVariable(t->src->next)))
                    continue;
                for (tagEDGE *edge = block->successors; edge; edge = edge->next) {
                    if (edge->block->loop != loop) {
                        LoptAddCandidate(t);
                        break;
                    }
                }
            }
        }
        break;
    }
    case 3: {
        // loads and stores through an induction variable, including block copies and fills
        for (tagBLOCK *block = loop->head; block != loop->tail->next; block = block->next) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (t->opcode == 0x510) {
                    if (t->dst->kind != 6 || !LoptIsInductionVariable(t->dst->src)
                        || Tuple::QuerySideEffectHelper(t, 1))
                        continue;
                    if (!LoptIsRegionConstant(t->src)) {
                        Tuple *load;
                        if (t->prev->opcode == 0x512 && t->prev->src->kind == 6
                            && !Tuple::CmpLeafs(t->src, t->prev->dst)
                            && LoptIsInductionVariable(t->prev->src->src)
                            && !Tuple::QuerySideEffectHelper(t->prev, 1))
                            load = t->prev->src;
                        else if ((t->type.BaseType() == 6 || t->type.BaseType() == 7) && t->src->kind == 6
                                 && LoptIsInductionVariable(t->src->src)
                                 && !Tuple::QuerySideEffectHelper(t->src, 1))
                            load = t->src;
                        else
                            continue;
                        if (ItfPartialInterf(t->dst, load))
                            continue;
                    }
                    LoptAddCandidate(t);
                } else if (t->kind == 0x12) {
                    unsigned short intrinsic = t->intrinNum;
                    if (intrinsic == 0xad) {
                        if (LoptIsInductionVariable(LoptGetArg(1, t))
                            && LoptIsRegionConstant(LoptGetArg(2, t))
                            && LoptIsRegionConstant(LoptGetArg(3, t)))
                            LoptAddCandidate(t);
                    } else if (intrinsic == 0xac) {
                        if (LoptIsInductionVariable(LoptGetArg(1, t))
                            && LoptIsInductionVariable(LoptGetArg(2, t))
                            && LoptIsRegionConstant(LoptGetArg(3, t))) {
                            Tuple *to = LoptFindSymSet(t->src);
                            if (!ItfPartialInterf(to, LoptFindSymSet(t->dst)))
                                LoptAddCandidate(t);
                        }
                    }
                }
            }
        }
        break;
    }
    case 5: {
        // copies in the preheader that a later statement subsumes
        tagBLOCK *preheader = loop->preheader;
        for (Tuple *t = preheader->first->next; t != preheader->last; t = t->next) {
            if (t->opcode != 0x510)
                continue;
            Tuple *src = t->src;
            if (!LoptIsInductionVariable(src) || !LoptGetSubsumeInfo(t->dst, loop))
                continue;
            tagSYM *sym = src->sym;
            tagGOPTLIST *defs = sym->defs;
            if (!defs || defs->next || ((Tuple *)defs->item)->cseState != 4
                || !GoptInstrDominates(t, (Tuple *)defs->item))
                continue;
            LoptAddCandidate(t);
            // used again before the loop: take it back
            Tuple *end = loop->field_2c->next;
            for (Tuple *use = t->next; use != end; use = use->next) {
                if ((use->flags & 1) && Tuple::FindSrcSym(use, sym)) {
                    LoptGetCandidate();
                    break;
                }
            }
        }
        break;
    }
    default: {
        // copies in the preheader into induction variables that stay inside the loop
        tagBLOCK *preheader = loop->preheader;
        for (Tuple *t = preheader->first->next; t != preheader->last; t = t->next) {
            if (t->opcode != 0x510)
                continue;
            Tuple *dst = t->dst;
            if (!LoptIsInductionVariable(dst) || LoptIsLoopLiveOut(dst))
                continue;
            tagSYM *sym = dst->sym;
            if (!(sym->flags3a & 1) || !sym->uses)
                continue;
            IVDef *def = sym->ivDef;
            if (!def)
                continue;
            Tuple *step = def->operand->next;
            switch (def->opcode) {
            case 0x539:
                LoptAddCandidate(t);
                break;
            case 0x53a:
                if (step->kind == 7)
                    LoptAddCandidate(t);
                break;
            case 0x53b:
                if (step->kind == 7 && step->value > 0 && !(step->value & (step->value - 1)))
                    LoptAddCandidate(t);
                break;
            }
        }
        break;
    }
    }
    return tls_ddc0;
}
