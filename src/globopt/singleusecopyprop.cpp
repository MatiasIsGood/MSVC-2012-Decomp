// Folding a copy into its only use: the pass over the whole function (globopt.obj).
// build: ltcg /O2 /Ob1
//
// One walk over the blocks, in order. For every candidate symbol in hand ("active") two lists are kept: the assignments
// that reach this point and the uses seen since. GoptSingleUseCpropUse decides at each use whether one of those
// assignments can be folded into it, marks it COPY_FOLDS and puts it on the symbol's `folds`. Whatever makes a fold
// wrong or useless afterwards marks the assignment COPY_STAYS, and that is final.
#include "cse_cprop.h"

// Tuple::cseState during this pass.
enum {
    COPY_FOLDS = 0xa,                               // a use was found that this assignment can be folded into
    COPY_STAYS = 0xb,
};

enum { FIRST_OPCODE_TABLE = 0x528 };

struct tagARC {
    tagARC *nextSucc;                               // 0x00
    tagARC *nextPred;                               // 0x04
    tagBLOCK *from;                                 // 0x08
    tagBLOCK *to;                                   // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    int field_4;
    tagARC *preds;                                  // 0x08
    tagARC *succs;                                  // 0x0c
    char field_10[0xc];
    Tuple *first;                                   // 0x1c: its KIND_BLOCK tuple
    Tuple *last;                                    // 0x20
    char field_24[8];
    tagBV *liveIn;                                  // 0x2c
    tagBV *liveOut;                                 // 0x30
    char field_34[0x84];
    int number;                                     // 0xb8: in the order of the walk
    char field_bc[8];
    tagGOPTLIST *copyState;                         // 0xc4: the active symbols at its end, with their lists
    int copyStateUsers;                             // 0xc8: successors that still have to read it
};

struct tagFLOW {
    tagBLOCK *first;
};

struct tagFUNC {
    char field_0[8];
    tagFLOW *flow;                                  // 0x08
};

struct tagSYMBOL {
    char field_0[0x49];
    unsigned char field_49;
};

struct tagSBVNEXTPOS {
    int field_0[3];
};

#define END_OF_ACTIVE ((tagSYM *)-1)                // ends the list through tagSYM::nextActive

extern __declspec(thread) tagBV *tls_de3c;          // the candidate symbols
extern __declspec(thread) int tls_de68;             // the block GoptSetInstrBlock gives to an expression
extern __declspec(thread) tagGOPTLIST *tls_de70;    // free list nodes
extern __declspec(thread) tagGOPTLIST *tls_de74;    // the statements to optimise again
extern __declspec(thread) tagBV *tls_ec14;          // symbols that are live outside the function's normal flow
extern __declspec(thread) int tls_1073c;
extern TupleType g_103e7930;                        // the type of a block copy's size

unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void SbvFree(tagBV *bv);
tagSYM *SymKeyToSym(unsigned long key);
void SymSetSyDef(tagSYM *sym, Tuple *def);
int WpaSymIsUserRestrict(tagSYM *sym);
int WpaSymCanBeRestrict(tagSYM *sym);
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *symbol);
int ItfTotalInterf(Tuple *a, Tuple *b);
unsigned long MapOpcode(unsigned long op);
Tuple *OptInstrExpr(Tuple *t);
void SduMoveTreeBefore(Tuple *where, Tuple *tree);
int SduWalkTree(Tuple *tree, unsigned char (__fastcall *visit)(Tuple *, int *));

void GoptListInit();
void GoptListTerm();
void GoptListAlloc();
void GoptListFree(tagGOPTLIST **list);
tagGOPTLIST *GoptListPush(tagGOPTLIST *list, void *item);
tagGOPTLIST *GoptListPop(tagGOPTLIST *list, void **item);
tagGOPTLIST *GoptListRemove(tagGOPTLIST *list, void *item);
tagGOPTLIST *GoptListAddUnique(tagGOPTLIST *list, Tuple *item);
void GoptRemove(Tuple *t);
Tuple *GoptFindTreeTop(Tuple *t);
Tuple *GoptConstantFold(Tuple *t, tagBLOCK *blk, tagFUNC *func);
void GoptCheckTooCheapCse(Tuple *t);
void GoptCheckTooCheapCseTree(Tuple *t);
unsigned char GoptSetInstrBlock(Tuple *t, int *);
unsigned char GoptSingleUseCopyPropLegal(Tuple *def, Tuple *use, tagSYM *sym);
unsigned char GoptSingleUseCopyPropOptimizeExprOk(Tuple *t, tagSYM *sym);
void GoptSingleUseCpropAliasRefIndex(unsigned pas);
void GoptSingleUseCpropAliasRefSym(tagSYM *sym);
void GoptSingleUseCpropDef(tagSYM *sym, Tuple *def, Tuple *instr, unsigned char unique);
void GoptSingleUseCpropUse(tagSYM *sym, Tuple *use, Tuple *instr, unsigned char merged);

// The list helpers that this function has in line.
static __forceinline tagGOPTLIST *ListPush(tagGOPTLIST *list, void *item)
{
    if (!tls_de70)
        GoptListAlloc();
    tagGOPTLIST *node = tls_de70;
    tls_de70 = node->next;
    node->next = list;
    node->tuple = (Tuple *)item;
    return node;
}

static __forceinline tagGOPTLIST *ListAddUnique(tagGOPTLIST *list, Tuple *item)
{
    for (tagGOPTLIST *n = list; n; n = n->next)
        if (n->tuple == item)
            return list;
    return ListPush(list, item);
}

static __forceinline void ListFree(tagGOPTLIST **list)
{
    tagGOPTLIST *last = *list;
    if (!last)
        return;
    for (; last->next; last = last->next) {
    }
    last->next = tls_de70;
    tls_de70 = *list;
    *list = 0;
}

// GoptSingleUseCpropDef's body for a definition in the instruction stream.
static __forceinline void CpropDef(tagSYM *sym, Tuple *def, Tuple *instr)
{
    for (tagGOPTLIST *n = sym->defs; n; n = n->next) {
        Tuple *t = n->tuple;
        if (!ItfTotalInterf(def, t->dst))
            t->cseState = COPY_STAYS;
    }
    ListFree(&sym->defs);
    ListFree(&sym->uses);
    if (instr->opcode != OP_ASSIGN)
        instr->cseState = COPY_STAYS;
    sym->defs = ListPush(sym->defs, instr);
    sym->defs->def = def;
}

static __forceinline void SetDefinition(Tuple *leaf, Tuple *def)
{
    if (leaf->sym->root->nextEquiv)
        SymSetSyDef(leaf->sym, def);
    else
        leaf->sym->definition = def;
}

static __forceinline int IsSingleDefRef(Tuple *leaf)
{
    return IsSymRef(leaf) && leaf->sym->definition;
}

// Bodies for two callees, so that the whole-program link knows what they leave alone, as it did for the original:
// FindSrcSym keeps edx, and nothing reads Remove's second argument.
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *src;
    for (src = t->src; src; src = src->next) {
        if (!((1 << src->kind) & 6))
            continue;
        tagSYM *s = src->sym;
        if (s == sym || (s->root == sym->root && s->offset < sym->size + sym->offset
                         && sym->offset < s->size + s->offset))
            break;
    }
    return src;
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
}

// @ 0x1010c770 open 91% frame: 0x44 bytes against 0x4c, inLoop and isSingleDef kept in memory; the operand switches start with a test for < 2; profile block order
void GoptSingleUseCopyProp(tagFUNC *func)
{
    if (!tls_de3c)
        return;

    for (Tuple *t = func->flow->first->first; t; t = t->next)
        t->pendingFolds = 0;

    tagSYM *candidates = 0;
    tagSBVNEXTPOS pos;
    for (unsigned long key = SbvNextEx(tls_de3c, &pos); key != -1; key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key);
        sym->isCandidate = 1;
        sym->nextCandidate = candidates;
        candidates = sym;
        sym->isLiveOutside = SbvTest(tls_ec14, key);
    }
    SbvFree(tls_de3c);
    tls_de3c = 0;
    if (!candidates)
        return;

    GoptListInit();
    Tuple::SetInstrBlock(func);

    Tuple *def;                                     // both are also written through by GoptListPop
    Tuple *tree;
    tagGOPTLIST *parameterDefs = 0;
    tagBLOCK *nextBlock;
    for (tagBLOCK *blk = func->flow->first; blk; blk = nextBlock) {
        nextBlock = blk->next;
        tagSYM *active = END_OF_ACTIVE;

        // What reaches the block: the lists left at the end of the predecessors already walked.
        for (tagARC *arc = blk->preds; arc; arc = arc->nextPred) {
            tagBLOCK *pred = arc->from;
            if (pred->number >= blk->number)
                continue;
            for (tagGOPTLIST *state = pred->copyState; state; state = state->next) {
                tagSYM *sym = state->sym;
                if (!sym->nextActive) {
                    sym->nextActive = active;
                    active = sym;
                }
                for (tagGOPTLIST *d = state->defs; d; d = d->next) {
                    Tuple *operand = d->def;
                    def = d->tuple;
                    sym->defs = ListAddUnique(sym->defs, def);
                    sym->defs->def = operand;
                }
                for (tagGOPTLIST *u = state->uses; u; u = u->next)
                    GoptSingleUseCpropUse(sym, u->use, u->tuple, 1);
            }
            if (--pred->copyStateUsers == 0) {
                for (tagGOPTLIST *state = pred->copyState; state; state = state->next) {
                    ListFree(&state->defs);
                    ListFree(&state->uses);
                }
                ListFree(&pred->copyState);
            }
        }

        // Where paths meet, a definition goes on only when it is the only one and has exactly one use so far.
        if (!blk->preds || blk->preds->nextPred) {
            for (tagSYM *sym = active; sym != END_OF_ACTIVE; sym = sym->nextActive) {
                if (sym->uses && !sym->uses->next && sym->defs && !sym->defs->next)
                    continue;
                for (tagGOPTLIST *d = sym->defs; d; d = d->next) {
                    def = d->tuple;
                    if (def->cseState != COPY_FOLDS)
                        def->cseState = COPY_STAYS;
                }
            }
        }

        for (Tuple *t = blk->first->next; t != blk->last; t = t->next) {
            if (t->flags & 1) {
                for (Tuple *src = t->src; src; src = src->next) {
                    int kind = src->kind;
                    if (kind < 2)
                        continue;
                    switch (kind) {
                    case 2: {
                        tagSYM *sym = src->sym->root;
                        if (!sym->isCandidate || WpaSymIsUserRestrict(sym))
                            break;
                        if (WpaSymCanBeRestrict(sym) && !SSGetIsWpaNoRestrict(sym->root->symbol))
                            break;
                        if (!sym->nextActive) {
                            sym->nextActive = active;
                            active = sym;
                        }
                        GoptSingleUseCpropUse(sym, src, t, 0);
                        break;
                    }
                    case 6:
                        GoptSingleUseCpropAliasRefIndex(src->index);
                        break;
                    case 0xb:
                        GoptSingleUseCpropAliasRefIndex(src->pas);
                        break;
                    }
                }
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    int kind = dst->kind;
                    if (kind < 2)
                        continue;
                    switch (kind) {
                    case 2: {
                        tagSYM *sym = dst->sym->root;
                        if (!sym->isCandidate)
                            break;
                        if (!sym->nextActive) {
                            sym->nextActive = active;
                            active = sym;
                        }
                        CpropDef(sym, dst, t);
                        break;
                    }
                    case 6:
                        GoptSingleUseCpropAliasRefIndex(dst->index);
                        break;
                    case 0xb:
                        GoptSingleUseCpropAliasRefIndex(dst->pas);
                        break;
                    }
                }

                // A call (but for two intrinsics) and opcode 0x548 end every copy that has no fold yet, and also those
                // with one whose source is a symbol with a single definition.
                if ((t->kind == 0x14 && t->opcode != 0x58f && !(t->opcode == 0x577 && (t->field_3c & 1)))
                    || t->opcode == 0x548
                    || (tls_1073c == 1 && t->kind == 0xe && t->callee && (t->callee->field_49 & 8))) {
                    for (tagSYM *sym = active; sym != END_OF_ACTIVE; sym = sym->nextActive) {
                        for (tagGOPTLIST *d = sym->defs; d; d = d->next) {
                            def = d->tuple;
                            if (def->cseState != COPY_FOLDS || IsSingleDefRef(def->src))
                                def->cseState = COPY_STAYS;
                        }
                    }
                }
            } else if (t->kind == 0x17) {
                // The function's entry: give each parameter an assignment of its own, removed again below.
                tagBLOCK *home = Tuple::FindBlock(t);
                for (tagSYM *sym = candidates; sym; sym = sym->nextCandidate) {
                    if (sym->storage != 5)
                        continue;
                    sym->nextActive = active;
                    active = sym;
                    TupleType type = sym->type;
                    Tuple *ref = Tuple::MakeSym(OP_SYMREF, type, sym);
                    if (type.BaseType() == 6 || type.BaseType() == 7) {
                        Tuple *size = Tuple::MakeIntConst(g_103e7930, (int)type.Size());
                        def = Tuple::MakeMbUnary(OP_BLOCKCOPY, type, ref, ref, size, Tuple::InsertAfter, t);
                        Tuple::SetKind(def, 0xc);
                        def->opcode = MapOpcode(OP_ASSIGN);
                    } else {
                        def = Tuple::MakeUnary(OP_ASSIGN, type, ref, ref, Tuple::InsertAfter, t);
                    }
                    Tuple *dst = def->dst;
                    parameterDefs = GoptListPush(parameterDefs, def);
                    GoptSingleUseCpropDef(sym, dst, def, 0);
                    def->cseState = COPY_STAYS;
                    def->home = home;
                }
            }
        }

        // The successors already walked are loops this block closes.
        int backArcs = 0;
        bool inLoop = false;
        tagBV *liveInLoop = 0;
        for (tagARC *arc = blk->succs; arc; arc = arc->nextSucc) {
            tagBLOCK *succ = arc->to;
            if (succ->number <= blk->number) {
                ++backArcs;
                if (!inLoop) {
                    inLoop = true;
                    liveInLoop = succ->liveIn;
                }
            }
        }

        tagBV *liveOut = blk->liveOut;
        for (tagSYM *sym = active; sym != END_OF_ACTIVE; sym = sym->nextActive) {
            // A value that lives on has another use: the fold found here would not be its only one.
            if (SbvTest(liveOut, sym->number)) {
                for (tagGOPTLIST *d = sym->defs; d; d = d->next) {
                    def = d->tuple;
                    if (def->cseState == COPY_FOLDS)
                        def->cseState = COPY_STAYS;
                }
            }
            if (sym->isLiveOutside) {
                GoptSingleUseCpropAliasRefSym(sym);
                GoptListFree(&sym->defs);
                GoptListFree(&sym->uses);
            } else if (liveInLoop) {
                for (tagSYM *part = sym->root; part; part = part->nextEquiv) {
                    if (part != sym
                        && !(part->offset < sym->size + sym->offset && sym->offset < part->size + part->offset))
                        continue;
                    if (SbvTest(liveInLoop, part->number)) {
                        GoptSingleUseCpropAliasRefSym(sym);
                        break;
                    }
                }
            }
        }

        int succs = 0;
        for (tagARC *arc = blk->succs; arc; arc = arc->nextSucc)
            ++succs;
        blk->copyStateUsers = succs - backArcs;
        if (blk->copyStateUsers > 0) {
            while (active != END_OF_ACTIVE) {
                tagSYM *sym = active;
                active = sym->nextActive;
                sym->nextActive = 0;
                if (sym->uses || sym->defs) {
                    blk->copyState = ListPush(blk->copyState, sym);
                    blk->copyState->defs = sym->defs;
                    blk->copyState->uses = sym->uses;
                    sym->defs = 0;
                    sym->uses = 0;
                }
            }
        } else {
            while (active != END_OF_ACTIVE) {
                tagSYM *sym = active;
                active = sym->nextActive;
                sym->nextActive = 0;
                GoptListFree(&sym->defs);
                GoptListFree(&sym->uses);
            }
        }
    }

    // Collect the folds that nothing spoiled, and count for every instruction the copies that go into it.
    tagGOPTLIST *folds = 0;
    tagSYM *nextSym;
    for (tagSYM *sym = candidates; sym; sym = nextSym) {
        nextSym = sym->nextCandidate;
        while (sym->folds) {
            tagGOPTLIST *n = sym->folds;
            sym->folds = n->next;
            Tuple *use = n->use;
            def = n->def;
            Tuple *src = Tuple::FindSrcSym(use, sym);
            if (def->cseState == COPY_FOLDS && (src->operandFlags & 0x4000)) {
                n->next = folds;
                use->pendingFolds++;
                folds = n;
            }
        }
        sym->folds = 0;
        sym->nextCandidate = 0;
    }
    tls_de74 = 0;

    // Fold. A copy that still waits for a fold of its own goes to the next round.
    while (folds) {
        tagGOPTLIST *later = 0;
        tagGOPTLIST *next;
        for (tagGOPTLIST *n = folds; n; n = next) {
            next = n->next;
            def = n->def;
            if (def->pendingFolds) {
                n->next = later;
                later = n;
                continue;
            }
            tagSYM *sym = def->dst->sym;
            Tuple *use = n->use;
            use->pendingFolds--;
            if (!GoptSingleUseCopyPropLegal(def, use, sym))
                continue;

            SduMoveTreeBefore(use, def);
            if (use->home != def->home) {
                tls_de68 = (int)use->home;
                SduWalkTree(def, GoptSetInstrBlock);
            }

            tree = Tuple::Copy(def->src, Mempool_0);
            Tuple *old = Tuple::FindSrcSym(use, sym);
            if (tree->type.bits != old->type.bits) {
                Tuple *convert = Tuple::MakeTmpUnary(OP_CONVERT, old->type, tree, Tuple::InsertBefore, use);
                tree = convert->dst;
                GoptCheckTooCheapCse(convert);
            }
            if ((old->operandFlags & 0x80) && !IsSymRef(tree))
                tree = Tuple::MakeTmpUnary(OP_ASSIGN, tree->type, tree, Tuple::InsertBefore, use)->dst;
            if (tree->type.BaseType() == 5
                && (use->opcode != OP_ASSIGN || IsSingleDefRef(use->dst))
                && use->opcode != OP_50D) {
                // the assignment rounded the value; something has to go on doing it
                Tuple *round = Tuple::MakeTmpUnary(OP_FPROUND, tree->type, tree, Tuple::InsertBefore, use);
                round->line = use->line;
                tree = round->dst;
                GoptCheckTooCheapCse(round);
            }
            Tuple::ReplaceSrc(use, old, tree);
            Tuple::Remove(def, 0);
            tls_de74 = GoptListRemove(tls_de74, def);

            if (GoptSingleUseCopyPropOptimizeExprOk(use, sym)) {
                switch (use->opcode) {
                case FIRST_OPCODE_TABLE:
                case OP_CBRANCH:
                case 0x546:
                case 0x550:
                case 0x58d:
                    break;
                default: {
                    // OptInstrExpr may put another instruction in place of this one: the symbol follows it.
                    Tuple *dst = use->dst;
                    volatile bool isSingleDef = false;
                    if (dst && IsSingleDefRef(dst)) {
                        isSingleDef = true;
                        SetDefinition(dst, 0);
                    }
                    use = OptInstrExpr(use);
                    if (isSingleDef)
                        SetDefinition(use->dst, use);
                    break;
                }
                }
            }
            tree = GoptFindTreeTop(use);
            tls_de74 = GoptListAddUnique(tls_de74, tree);
        }
        folds = later;
    }

    for (;;) {
        tls_de74 = GoptListPop(tls_de74, (void **)&tree);
        if (!tree)
            break;
        Tuple *t = tree = OptInstrExpr(tree);
        GoptCheckTooCheapCseTree(t);
        if (t->kind == 0x11)
            t = t->src->next->sym->definition;
        GoptConstantFold(t, Tuple::FindBlock(t), func);
    }

    for (;;) {
        parameterDefs = GoptListPop(parameterDefs, (void **)&def);
        if (!def)
            break;
        GoptRemove(def);
    }

    for (Tuple *t = func->flow->first->first; t; t = t->next) {
        if (t->flags & 1)
            t->home = 0;
        if (t->cseState >= COPY_FOLDS && t->cseState <= COPY_STAYS)
            t->cseState = 0;
    }
    GoptListTerm();
}
