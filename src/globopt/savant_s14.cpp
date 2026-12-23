// Global optimiser: range folding of compares, compare-branch redirection, and the
// non-induction variables of a loop.
// build: /O2

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagLOOP;
struct tagARC;
struct tagGOPTLIST;
struct tagBV;
struct tagSBV;
struct tagSBV;
struct tagGRAPH;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;
struct tagPAS;

enum TyBaseType { TB_INT = 2 };
enum TyFEAlign { FE_ALIGN_4 = 4 };
enum tagMEMPOOL { tagMEMPOOL_9 = 9 };

class Tuple;

class TupleType {
public:
    unsigned bits;                                  // 0x00: bits 12..16 are the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int CanEnreg() const;
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
    friend int __fastcall GoptRangeCmpFold(Tuple *, tagFUNC *);
};

#pragma pack(push, 1)
struct tagSBV {
    unsigned long firstBit;                         // 0x00
    unsigned __int64 bits;                          // 0x04
    tagSBV *next;                               // 0x0c
};
struct tagSBVNEXTPOS {
    tagSBV *node;                              // 0x00
    unsigned __int64 remaining;                     // 0x04
};
struct tagBV {
    tagSBV *head;                              // 0x00
    unsigned char pool;                            // 0x04
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    void *field_1c;                                 // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union {
        tagSYM *sym;                                // 0x24
        tagSYMBOL *symbol;
        struct {
            unsigned char field_24;
            unsigned char field_25;
        };
    };
    union {
        __int64 value;                              // 0x28: of a constant
        tagSYM *reg;
        int field_28;
        tagBLOCK *labelBlock;
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    union { int field_3c; Tuple *branchList; };      // 0x3c
    int field_40;                                   // 0x40

    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static tagBLOCK *FindBlock(Tuple *t);
    static void SwapSrcs(Tuple *t);
    static Tuple *FindUse(Tuple *t, Tuple **out);
    static void Remove(Tuple *t, int how);
    static void RemoveBranch(Tuple *branch);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *dest, int flag);
    static Tuple *FindPrevLabelOrInstrBB(Tuple *t);
    static Tuple *FindPrevInstrBB(Tuple *t);
    static Tuple *FindNextInstr(Tuple *t);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeLabel(tagSYMBOL *sym);
};

#pragma pack(push, 1)
struct tagSYM {
    unsigned bits;                                  // 0x00
    void *field_4;                                  // 0x04
    unsigned short field_8;                         // 0x08
    unsigned char field_a;                          // 0x0a
    unsigned char field_b;                          // 0x0b
    void *field_c;                                  // 0x0c
    void *field_10;                                 // 0x10
    void *field_14;                                 // 0x14
    void *field_18;                                 // 0x18
    void *field_1c;                                 // 0x1c
    union { unsigned field_20; __int64 liveRange; };// 0x20
    union { tagSYM *field_24; int start; };          // 0x24
    union { int field_28; int length; __int64 bound; };// 0x28
    void *field_2c;                                 // 0x2c
    void *field_30;                                 // 0x30
    void *field_34;                                 // 0x34
    void *field_38;                                 // 0x38
    void *field_3c;                                 // 0x3c
    char field_40[0x15];                            // 0x40
};

struct tagSYMBOL {
    char field_0[0x37];                             // 0x00
    void *field_37;                                 // 0x37
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    char field_4[0x18];                             // 0x04
    Tuple *marker;                                  // 0x1c
    Tuple *last;                                    // 0x20
    char field_24[0x88];                            // 0x24
    tagLOOP *loop;                                  // 0xac
};

struct tagLOOP {
    tagLOOP *next;                                  // 0x00
    void *field_4;                                  // 0x04
    char field_8[0xc];                              // 0x08
    tagBLOCK *field_14;                             // 0x14
    tagBLOCK **field_18;                            // 0x18
    char field_1c[0x24];                            // 0x1c
    tagFUNC *func;                                  // 0x40
};

struct GoptThreadState {
    char field_0[0x1073c];                          // 0x00
    int foldMode;                                   // 0x1073c: 1: no folding; 2: only what the profile saw
};
#pragma pack(pop)

extern __declspec(thread) GoptThreadState tls_0;
extern __declspec(thread) tagBV *tls_dd94;
extern __declspec(thread) tagBV *tls_dd9c;
extern __declspec(thread) tagBV *tls_dda0;
extern __declspec(thread) tagBV *tls_ddbc;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;
extern const unsigned __int64 BIT_masks[];
extern const unsigned char TupCCReverse[];

struct tagARC {
    tagARC *nextOut;                                // 0x00
    tagARC *nextIn;                                 // 0x04
    tagBLOCK *source;                               // 0x08
    tagBLOCK *destination;                          // 0x0c
};

struct tagFUNC {
    char field_0[8];                                // 0x00
    tagGRAPH *graph;                                // 0x08
    char field_c[0x3c];                             // 0x0c
    int field_48;                                   // 0x48
};

struct tagGRAPHEDGE;
struct tagGRAPH {
    char field_0[8];                                // 0x00
    tagGRAPHEDGE *edges;                            // 0x08
};

static inline int IsCondBranch(Tuple *t)
{
    unsigned long op = t->opcode;
    return t->field_3c || op == 0x54d
        || (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af);
}

void __fastcall GoptDeleteFlowArc(tagBLOCK *src, tagBLOCK *dst, tagFUNC *func, int flag);
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b, unsigned char c,
                                        unsigned char d);
void __fastcall PogoFixCBranch(Tuple *t, unsigned char kind);
int __fastcall ItfKilledInRange(Tuple *first, Tuple *last, Tuple *other);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvFree(tagBV *bv);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
Tuple *__fastcall ItfGetPas(tagPAS *pas, unsigned index);
unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char kind);
unsigned char __fastcall QuerySideEffectDst(Tuple *t);
tagSYMBOL *__fastcall newlabel();
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
void __fastcall GrDeleteEdge(tagGRAPH *graph, tagGRAPHEDGE *edge);
tagARC *__fastcall FgAddArc(tagFUNC *func, tagBLOCK *src, tagBLOCK *dst);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);
Tuple *__fastcall FgMakeGoto(Tuple *from, Tuple *to);
void __fastcall PogoFgFixRedirectedCompare(Tuple *branch, Tuple *instr, int a, int b);

static inline int RegKind(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10155b40 open 80% regalloc: the shape of the two compares is there, but the original keeps the 64-bit operands in memory ([ebp-8]/[ebp-0xc] and [ebp-0x14]/[ebp-0x18]) where this build keeps them in registers, the frame is one dword smaller, and the original shares one epilogue
int __fastcall GoptRangeCmpFold(Tuple *t, tagFUNC *func)
{
    if (tls_0.foldMode == 1)
        return 0;
    if (t->opcode != 0x53d)
        return 0;
    Tuple *dst = t->dst;
    if (!dst || !RegKind(dst) || !dst->sym->field_18)
        return 0;

    Tuple *src = t->src;
    Tuple *other = src->next;
    __int64 a;
    Tuple *constant;
    int swapped;
    if (src->kind == 7) {
        a = src->value;
        constant = src;
        swapped = 1;
    } else if (other->kind == 7) {
        a = other->value;
        constant = other;
        other = src;
        swapped = 0;
    } else {
        return 0;
    }

    Tuple *use = Tuple::FindUseSym(t, dst->sym, 0);
    if (!use || use->kind != 0x11)
        return 0;
    if (tls_0.foldMode == 2) {
        tagSYM *reg = use->reg;
        if (reg->liveRange > reg->bound)
            return 0;
    }

    unsigned char cc1;
    if (swapped)
        cc1 = TupCCReverse[use->condition & 0x1f];
    else
        cc1 = use->condition & 0x1f;
    Tuple *id = (Tuple *)use->src->symbol->field_37;
    if (!id)
        return 0;

    Tuple *n = use;
    for (;;) {
        n = n->next;
        if (!n)
            return 0;
        if (!(n->flags & 1) && n->kind != 0x1a)
            continue;
        if (n->opcode >= 0x53f && n->opcode <= 0x544)
            continue;
        if (n->opcode == 0x53d)
            break;
        return 0;
    }

    if (t->type.bits != n->type.bits)
        return 0;
    Tuple *dst2 = n->dst;
    if (!dst2 || !RegKind(dst2) || !dst2->sym->field_18)
        return 0;

    Tuple *src2 = n->src;
    Tuple *other2 = src2->next;
    __int64 b;
    int firstConst;
    if (src2->kind == 7) {
        if (Tuple::CmpLeafs(other2, other))
            return 0;
        b = src2->value;
        firstConst = 1;
    } else if (other2->kind == 7) {
        if (Tuple::CmpLeafs(src2, other))
            return 0;
        b = other2->value;
        firstConst = 0;
    } else {
        return 0;
    }

    if (ItfKilledInRange(t, n, other))
        return 0;
    Tuple *use2 = Tuple::FindUse(n, 0);
    if (!use2 || use2->kind != 0x11)
        return 0;
    unsigned char cc2;
    if (firstConst)
        cc2 = TupCCReverse[use2->condition & 0x1f];
    else
        cc2 = use2->condition & 0x1f;
    Tuple *id2 = (Tuple *)use2->src->symbol->field_37;
    if (!id2 || id != id2)
        return 0;

    __int64 lo, hi;
    if (cc1 == 3 || cc1 == 5) {
        if (cc1 == 5)
            ++a;
        if (cc2 == 4) {
            lo = a;
            hi = b;
        } else if (cc2 == 6) {
            lo = a;
            hi = b - 1;
        } else {
            return 0;
        }
    } else if (cc1 == 4 || cc1 == 6) {
        if (cc1 == 6)
            --a;
        if (cc2 == 3) {
            lo = b;
            hi = a;
        } else if (cc2 == 5) {
            lo = b + 1;
            hi = a;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    if (lo > hi)
        return 0;

    Tuple *ic = Tuple::MakeIntConst(other->type, lo);
    Tuple *nt = Tuple::MakeTmpBinary(0x52d, other->type, other, ic, Tuple::InsertBefore, t);
    Tuple::ReplaceSrc(t, other, nt->dst);
    __int64 diff = hi - lo;
    constant->value = diff;
    if (swapped)
        Tuple::SwapSrcs(t);
    if (tls_0.foldMode == 2) {
        tagSYM *reg = use->reg;
        tagSYM *reg2 = use2->reg;
        reg->liveRange += reg2->liveRange;
        reg->bound = reg2->bound;
        PogoFixCBranch(use, 4);
    }
    TupleType tt;
    tt.Init(TB_INT, (unsigned short)(t->type.bits & 0xfff), (TyFEAlign)(unsigned)(diff >> 32));
    t->type = tt;
    use->condition = (use->condition & 0xe4) | 4;
    tagBLOCK *b1 = Tuple::FindBlock(t);
    tagBLOCK *b2 = Tuple::FindBlock(use2);
    GoptDeleteFlowArc(b2, b1, func, 0);
    Tuple::Remove(use, 0);
    Tuple::RemoveBranch(use2);
    GoptRehashLexicalHelper(t, 0, 0, 0, 0);
    GoptRehashLexicalHelper(nt, 0, 0, 0, 0);
    return 1;
}

static inline int IsBranchOpcode(unsigned long op)
{
    return op == 0x54d || (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f
                          && op != 0x6ae && op != 0x6af);
}

// @ 0x10162520 open 50% partial: the label search, the branch redirect and the arc replacement are written; the backward walk over the branch chain and the opcode cases are simplified
tagARC *__fastcall GoptRedirectConstantCompareJump(tagFUNC *func, tagARC *arc, Tuple *use, int taken,
                                                   tagBLOCK *dest, Tuple *copy)
{
    tagBLOCK *source = arc->source;
    tagBLOCK *destination = arc->destination;
    Tuple *first = destination->marker->next;

    Tuple *target;
    if (taken) {
        target = (Tuple *)use->src->symbol->field_37;
    } else {
        Tuple *next = use->next;
        if (next->kind != 0x11 || IsCondBranch(next)) {
            target = next->next;
            if (target->kind != 0x1a) {
                tls_dcbc = use->line;
                if (use->line)
                    tls_dcb0 = use->line + func->field_48;
                target = Tuple::MakeLabel(newlabel());
                Tuple::InsertAfter(next, target);
                target->labelBlock = dest->next;
            }
        } else {
            target = (Tuple *)next->src->symbol->field_37;
        }
    }

    // Walk back from the end of the source block to the branch that tests the compare.
    Tuple *branch = Tuple::FindPrevLabelOrInstrBB(source->last);
    while (branch && !(branch->kind == 0x11 && IsBranchOpcode(branch->opcode)
                       && (Tuple *)branch->src->symbol->field_37 == first)) {
        if (branch->kind == 0x13)
            break;
        Tuple *prev = Tuple::FindPrevInstrBB(branch);
        branch = prev;
    }

    int mode = 1;
    void *deadList = 0;
    for (;;) {
        tagBLOCK *block = 0;
        if (branch && branch->kind == 0x11) {
            block = Tuple::FindBlock(branch);
        }
        if (tls_0.foldMode == 2 && block) {
            PogoFgFixRedirectedCompare(branch, use, taken == 0, target == first);
        }
        if (copy) {
            Tuple *c = Tuple::Copy(copy, tagMEMPOOL_9);
            Tuple::InsertBefore(branch, c);
        }
        if (mode)
            Tuple::ReplaceBranchTarget(branch, target, 1);
        if (destination == target->labelBlock)
            return arc->nextOut;
        tagGRAPHEDGE *edge = GrFindEdge((tagGRAPHNODE *)source, (tagGRAPHNODE *)destination);
        if (!edge)
            return arc;
        GrDeleteEdge(func->graph, edge);
        tagARC *nw = FgAddArc(func, source, target->labelBlock);
        deadList = GoptListPush((tagGOPTLIST *)deadList, destination);
        if (!mode)
            return nw;
        destination = target->labelBlock;
    }
}

// The symbol lists of a memory operand: the sets of symbols a PAS may touch.
struct tagSYMList {
    char field_0[8];                                // 0x00
    unsigned char field_8;                          // 0x08: what the entry is
    char field_9[3];                                // 0x09
    tagSYM *field_c;                                // 0x0c
    tagSYM *field_10;                               // 0x10: next entry
    char field_14[0x24];                            // 0x14
    tagSYMList *field_38;                           // 0x38: next list
};

// Setting a bit of a bit vector, written as the vector's own inline helper so that the
// node search and allocation stay in line.
static inline void SetBit(tagBV *bv, unsigned long bit)
{
    tagSBV **link = &bv->head;
    unsigned long key = bit & ~63UL;
    while (*link && (*link)->firstBit < key)
        link = &(*link)->next;
    tagSBV *node = *link;
    if (!node || node->firstBit != key) {
        node = SbvAlloc(bv);
        node->firstBit = key;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[bit & 63];
}

static inline int RangeOverlaps(tagSYM *a, tagSYM *b)
{
    if (a->start + a->length <= b->start)
        return 0;
    if (b->start + b->length <= a->start)
        return 0;
    return 1;
}

// @ 0x100d2990 open 59% partial: the block/instruction walks and their bit-vector sets are written; the opcode cases and the symbol range test are simplified
void __fastcall LoptFindNonInductionVariables(tagLOOP *loop)
{
    tagBV *bv = BvAllocPbv(tagMEMPOOL_9);
    bv->pool = 9;

    tagBLOCK *blk = loop->field_14;
    while (blk != *loop->field_18) {
        int outside = blk->loop != loop;
        for (Tuple *t = blk->marker->next; t != blk->last; t = t->next) {
            if (!(t->flags & 1) || t->field_25 == 0x12)
                continue;
            for (Tuple *s = t->src; s; s = s->next) {
                if (s->kind == 6 || s->kind == 0xb) {
                    tagSYMList *list = (tagSYMList *)ItfGetPas((tagPAS *)s->sym, 0);
                    for (tagSYMList *p = list; p; p = p->field_38) {
                        for (tagSYMList *q = (tagSYMList *)p->field_0; q; q = (tagSYMList *)q->field_10) {
                            if (q->field_8 == 0xc)
                                break;
                            for (tagSYM *r = q->field_c; r; r = (tagSYM *)r->field_10)
                                SetBit(tls_dd94, r->field_20);
                        }
                    }
                } else if ((1 << s->kind) & 6) {
                    if (!s->sym->field_18) {
                        SetBit(tls_ddbc, s->sym->field_20);
                        if (QuerySideEffectHelper(s, 1))
                            SetBit(tls_dd9c, s->sym->field_20);
                    }
                }
            }
            for (Tuple *s = t->dst; s; s = s->next) {
                if ((1 << s->kind) & 6) {
                    if (!s->sym->field_18) {
                        SetBit(bv, s->sym->field_20);
                        if (QuerySideEffectDst(s)) {
                            SetBit(tls_dd9c, s->sym->field_20);
                            SetBit(tls_dda0, s->sym->field_20);
                        }
                    }
                }
            }

            // The compare and assignment instructions collected for the range test below.
            tagSBVNEXTPOS pos;
            switch (t->opcode) {
            case 0x510:
            case 0x524:
                if ((t->type.bits >> 12) != 6 && (t->type.bits >> 12) != 7)
                    break;
                // fall through to the range walk
            default:
                continue;
            }
            pos.node = 0;
            for (;;) {
                unsigned long key = SbvNextEx(tls_ddbc, &pos);
                if (key == ~0UL)
                    break;
                tagSYM *sym = SymKeyToSym(key);
                if (!sym->field_c)
                    continue;
                for (tagSYM *u = (tagSYM *)sym->field_c; u; u = (tagSYM *)u->field_10) {
                    if (!SbvTestBit(tls_ddbc, u->field_20))
                        continue;
                    if (sym != u && !RangeOverlaps(sym, u))
                        continue;
                    if (SbvTestBit(tls_dd9c, u->field_20))
                        continue;
                    SetBit(tls_dd9c, u->field_20);
                    SetBit(tls_dda0, u->field_20);
                }
            }
        }
        blk = blk->next;
    }
    SbvFree(bv);
}
