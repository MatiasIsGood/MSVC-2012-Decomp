// Global optimisation: equivalence classes, reaching definitions and flow-arc/tuple deletion.
// build: /Oi
#include "tuple.h"
#include "globopt.h"
#include "accessors.h"

CHECKED_READ(field_24)

CHECKED_READ(kind)

CHECKED_READ(flags)
CHECKED_READ(field_a)
CHECKED_READ(field_20)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord g_100013b4[];

struct tagLOOP;

enum tagMEMPOOL : int { Mempool_8 = 8, Mempool_13 = 13 };

struct tagSBV {
    unsigned long firstBit;             // +0
    unsigned low;                       // +4
    unsigned high;                      // +8
    tagSBV *next;                       // +c
};

struct tagBV {
    tagSBV *head;                       // +0
    unsigned char pool;                 // +8, bit fields
    unsigned bitCount;                  // +8, bits 8..31
};

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
tagBV *__fastcall SbvCreateFrom(tagBV *src);
void __fastcall SbvMinus(tagBV *a, tagBV *b);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *t);

struct tagGOPTLIST;
tagGOPTLIST *__fastcall GoptListRemove(tagGOPTLIST *head, tagGOPTLIST *node, void *extra);
void __fastcall GoptRemove(Tuple *t);
void __fastcall GdfNoteDeadStore(Tuple *t);
struct tagGRAPH;
struct tagFLOWGRAPH;
struct tagGRAPHEDGE;
struct tagGRAPHNODE;
void __fastcall FgCorrectDominatorsGraph(tagFLOWGRAPH *graph);
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
void __fastcall GrDeleteEdge(tagGRAPH *graph, tagGRAPHEDGE *edge);
void __fastcall SymFree(tagSYM *sym);
void __fastcall GdfUpdateRangeAvail(tagBLOCK *a, tagBLOCK *b);
void __fastcall GdfAvailableExpressions(tagBLOCK *a, tagBLOCK *b);
tagBLOCK *__fastcall LoptGetLastBlock(void *loop);
tagBV *__fastcall GoptCountLoopAvailOut(void *loop);
void __fastcall GoptOptimizeLoopHelper(void *loop, void *func);
void __fastcall GoptDeleteTuples(tagBLOCK *blk, int flag);
unsigned __fastcall MapOpcode(unsigned op);
int __fastcall HasVolatile(Tuple *t);
unsigned char __fastcall GoptLocalForwardCopyPropagation(Tuple *t);
unsigned char __fastcall GoptLocalReverseCopyPropagation(Tuple *t);
int __fastcall IsCompatibleWith(void *type, void *other);
Tuple *__fastcall ReplaceDst(Tuple *a, Tuple *b, Tuple *c);
Tuple *__fastcall ChangeLeafType(Tuple *a, Tuple *b, TupleType type);
Tuple *__fastcall ChangeToSym(Tuple *a, Tuple *b);

struct TupleRemove {
    static void Remove(Tuple *t, int flag);
    static void RemoveBranch(Tuple *t);
    static void RemoveSwitch(Tuple *t);
    static void RemoveLabel(Tuple *t);
};

struct GloboptTls {
    char pad_0[0xde10];
    tagBV *candidates;                  // +0xde10, bit set of equiv-class candidates
    char pad_1[0xde3c - 0xde14];
    tagBV *singleUseList;               // +0xde3c
    Tuple *nextTuple;                   // +0xde40
    char pad_2[0xde48 - 0xde44];
    unsigned char domValid;             // +0xde48
    char pad_3[0xde50 - 0xde49];
    unsigned char rebuildFlowGraph;     // +0xde50
    char pad_4[0xde58 - 0xde51];
    unsigned char localFlag;            // +0xde58
    char pad_5[0xde74 - 0xde59];
    tagGOPTLIST *goptList;              // +0xde74
};
extern __declspec(thread) GloboptTls tls_0;

// An equivalence class is live when any of its cells is in the candidate bit set, or when the range of one cell
// overlaps that of a cell in the class reached through field_c.
// @ 0x1015ccc0 open 90% other: the compiler shares the two bit-set walks through different temporaries, and keeps both range end points live
int __fastcall GoptEquivClassIsLive(tagSYM *sym, tagBV *set1, tagBV *set2)
{
    if (SbvTestBit(set1, sym->field_20))
        return 1;
    tagSYM *root = (tagSYM *)sym->field_c;
    tagSYM *p;
    for (p = root; p; p = (tagSYM *)p->field_10) {
        if (p != sym &&
            (int)p->field_28 < (int)sym->field_24 + (int)sym->field_28 &&
            (int)sym->field_28 < (int)p->field_24 + (int)p->field_28 &&
            SbvTestBit(set1, p->field_20))
            break;
    }
    if (!p)
        return 0;
    int size = (int)root->field_24;
    if (size > 32)
        return 1;
    unsigned uncovered = ~0u;
    for (p = root; p; p = (tagSYM *)p->field_10) {
        if (SbvTestBit(set2, p->field_20)) {
            int end = (int)p->field_24 + (int)p->field_28;
            for (int bit = (int)p->field_28; bit < end; ++bit)
                uncovered &= ~(1u << (bit & 31));
        }
    }
    if (!(uncovered & ((1u << (size & 31)) - 1)))
        return 0;
    return 1;
}

// An expression is compromised when a value in its class was defined by a store that the compiler marked as writing
// through a pointer.
// @ 0x100592b0 open other: the build keeps the TLS base in a stack slot and uses different registers for the two inner walks
bool __fastcall GoptIsCompromisedExpression(Tuple *t)
{
    GloboptTls *tls = &tls_0;
    if (tls->localFlag)
        return false;
    tagSYM *sym = (tagSYM *)t->dst->field_24;
    Tuple *def = (Tuple *)sym->field_1c;
    if (!def)
        return false;
    Tuple *list = *(Tuple **)((char *)sym + 0x44);
    if (!list)
        return false;
    if (*(int *)list != 0)
        return false;
    if (def->opcode == 0x51a || def->opcode == 0x510)
        return false;
    if (SbvTestBit(tls->candidates, sym->field_20))
        return t->opcode == 0x510;
    if (t->opcode == 0x510)
        return true;
    for (Tuple *p = list;;) {
        tagSYM *s = (tagSYM *)p->next->field_24;
        if (SbvTestBit(tls->candidates, s->field_20))
            return true;
        tagSYM *s2 = (tagSYM *)t->dst->field_24;
        if (s2->field_20 == s->field_20)
            return true;
        p = p->next;
        if (!p)
            return false;
    }
}

// Build the conservative set of expressions reaching the end of a loop.
// @ 0x101564e0 open 75% other: the build assigns the loop's bit sets to different registers and merges the allocation blocks
void __fastcall GoptBuildConservativeReaching(tagLOOP *loop)
{
    struct Loop { char pad[0x14]; tagBLOCK *blocks; tagBLOCK *end; };
    Loop *l = (Loop *)loop;
    tagBLOCK *blk = l->blocks;
    for (;;) {
        blk = *(tagBLOCK **)blk;
        if (blk == l->end)
            return;
        Tuple *instr = (Tuple *)((char *)blk + 0x1c);
        Tuple *end = (Tuple *)((char *)blk + 0x20);
        for (Tuple *t = instr->next; t != end; t = t->next) {
            if (!(Read_flags(t) & 1))
                continue;
            tagSYM *sym = (tagSYM *)t->field_24;
            if (!sym)
                continue;
            if (Read_field_a(sym) != 2)
                continue;
            tagSYM *base = (tagSYM *)sym->field_24;
            if (!base || *(int *)((char *)base + 0x1c) == 0)
                continue;
            void *set = *(void **)((char *)t + 0x2c);
            if (set)
                break;
            unsigned bit = Read_field_20(base);
            unsigned chunk = bit & ~63u;
            tagBV *cur = (tagBV *)((char *)loop + 0x18);
            tagSBV *node = cur->head;
            if (node) {
                while (node->firstBit < chunk)
                    node = node->next;
                if (node && node->firstBit == chunk) {
                    node->low |= (unsigned)BIT_masks[bit & 63];
                    node->high |= (unsigned)g_100013b4[bit & 63];
                }
            } else {
                node = SbvAlloc(cur);
                node->firstBit = chunk;
                node->next = cur->head;
                node->low |= (unsigned)BIT_masks[bit & 63];
                node->high |= (unsigned)g_100013b4[bit & 63];
                cur->head = node;
            }
        }
    }
}

// Rebuild the candidate list for single-use copy propagation from the tuples of the first block.
// @ 0x1009b790 open other: the build keeps the bit-vector base in a stack slot and tail-merges the two free paths
void __fastcall GoptSingleUseCopyPropRebuildCandidateList(tagFUNC *func)
{
    struct Func { char pad[8]; struct Graph { tagBLOCK *first; } *graph; };
    Func *f = (Func *)func;
    GloboptTls *tls = &tls_0;
    if (tls->singleUseList) {
        SbvFree(tls->singleUseList);
        tls->singleUseList = 0;
    }
    tagBV *list = BvAllocPbv(Mempool_8);
    *(unsigned char *)((char *)list + 4) = 8;
    tagBLOCK *blk = f->graph->first;
    for (Tuple *t = ((Tuple *)((char *)blk + 0x1c))->next; t; t = t->next) {
        if (t->opcode != 0x510)
            continue;
        tagSYM *sym = (tagSYM *)t->dst->field_24;
        if (sym->field_a != 2)
            continue;
        unsigned bit = ((tagSYM *)sym->field_24)->field_20;
        unsigned chunk = bit & ~63u;
        tagSBV *node = list->head;
        if (node) {
            while (node->firstBit < chunk)
                node = node->next;
            if (node && node->firstBit == chunk) {
                node->low |= (unsigned)BIT_masks[bit & 63];
                node->high |= (unsigned)g_100013b4[bit & 63];
            }
        } else {
            node = SbvAlloc(list);
            node->firstBit = chunk;
            node->next = list->head;
            node->low |= (unsigned)BIT_masks[bit & 63];
            node->high |= (unsigned)g_100013b4[bit & 63];
            list->head = node;
        }
    }
    if (*(int *)list != 0)
        tls->singleUseList = list;
    else
        SbvFree(list);
}

struct tagGRAPHEDGE {
    void *field_0;
    tagGRAPHEDGE *next;             // 0x04
};
struct tagGRAPHNODE {
    tagGRAPHNODE *next;
    tagGRAPHNODE *prev;             // 0x04
    tagGRAPHEDGE *preds;            // 0x08
    tagGRAPHEDGE *succs;            // 0x0c
};
// A block as the flow graph sees it.
struct FlowBlock : tagGRAPHNODE {
    char field_10[8];
    unsigned flags;                 // 0x18: 0x2000000 when its tuples are deleted
    char field_1c[0x80];
    BitWord **dominators;           // 0x9c: a bit for every block that dominates this one
    char field_a0[0x18];
    unsigned long number;           // 0xb8
};
struct tagGRAPH { tagGRAPHNODE *first; };
struct tagFLOWGRAPH : tagGRAPH {};
struct FlowFunc {
    char field_0[8];
    tagFLOWGRAPH *graph;             // 0x08
};

struct FlowTls {
    char field_0[0xde48];
    unsigned char changed;          // arcs were deleted since the graph was built
};
extern __declspec(thread) FlowTls tls_8;
CHECKED_READ(changed)

// Delete a flow arc. When the block it led to is left without predecessors, delete the tuples and arcs of every block
// that it dominates.
// @ 0x10156f10 forced 0,1,2,3,4,5,6,16,7,8,9,14,15,11,12,13,17,10; reg _arc$1 edx
void __fastcall GoptDeleteFlowArc(tagBLOCK *from, tagBLOCK *to, tagFUNC *f, int flag)
{
    FlowFunc *func = (FlowFunc *)f;
    FlowBlock *target = (FlowBlock *)to;
    if (from) {
        if (Read_changed(&tls_8) && !target->preds->next)
            FgCorrectDominatorsGraph(func->graph);
        GrDeleteEdge(func->graph, GrFindEdge((tagGRAPHNODE *)from, target));
    }
    if (!target->preds) {
        for (FlowBlock *block = (FlowBlock *)func->graph->first; block; block = (FlowBlock *)block->next) {
            if (block->flags & 0x2000000)
                continue;
            unsigned long number = target->number;
            if (((*block->dominators)[number >> 6] & BIT_masks[number & 63]) || (!block->preds && block->prev)) {
                block->flags |= 0x2000000;
                GoptDeleteTuples((tagBLOCK *)block, flag);
                while (tagGRAPHEDGE *arc = block->succs)
                    GrDeleteEdge(func->graph, arc);
            }
        }
    }
    tls_8.changed = 1;
}

// Remove all tuples of a block, handling the special tuple kinds on the way.
// @ 0x10157000 open other: the compiler uses a different register for the tuple list and places the cold dead-store path out of line
void __fastcall GoptDeleteTuples(tagBLOCK *blk, int flag)
{
    Tuple *end = (Tuple *)((char *)blk + 0x20);
    for (Tuple *t = ((Tuple *)((char *)blk + 0x1c))->next; t != end;) {
        Tuple *next = t->next;
        GloboptTls *tls = &tls_0;
        if (flag) {
            if (t->flags & 1)
                GdfNoteDeadStore(t);
        } else if (tls->goptList) {
            tls->goptList = GoptListRemove(tls->goptList, (tagGOPTLIST *)t, 0);
        }
        switch (t->kind) {
        case 0x11:
            TupleRemove::RemoveBranch(t);
            break;
        case 0x13:
            TupleRemove::RemoveSwitch(t);
            break;
        case 0x16:
        case 0x1a:
            if (!t->src)
                TupleRemove::RemoveLabel(t);
            break;
        default:
            if (t->opcode == 0x528)
                TupleRemove::RemoveBranch(t);
            else
                TupleRemove::Remove(t, 0);
            break;
        }
        Tuple *sym = t->src ? *(Tuple **)((char *)t->src + 0x24) : 0;
        if (sym) {
            unsigned char k = sym->kind;
            if (((1u << k) & 6) != 0) {
                if (*(void **)((char *)sym + 0x18)) {
                    if (*(int *)((char *)*(void **)((char *)sym + 0xc) + 0x10) != 0)
                        SymSetSyDef((tagSYM *)*(void **)((char *)sym + 0xc), 0);
                    else {
                        *(Tuple **)((char *)sym + 0x18) = 0;
                        ChangeToSym(sym, t->src);
                    }
                }
            }
        }
        t = next;
    }
}

// Constant-fold a strcpy-like call by counting the non-zero bytes of the constant string.
// @ 0x10156070 open layout: the original places the wide-string branch in the cold area and keeps the result in a different register
Tuple *__fastcall GoptFoldConstantStrlen(Tuple *t)
{
    Tuple *p = (Tuple *)t->src->field_24;
    tagSYM *sym2 = (tagSYM *)p->prev->src->field_24;
    tagSYMBOL *sym = (tagSYMBOL *)*(void **)((char *)sym2 + 0xc);
    if (!(sym->field_20 & 0x480) || !SsrIsInConst(sym))
        return t;
    tagWcstr *wc = (tagWcstr *)sym->field_37;
    tagWcsData *d = (tagWcsData *)wc->field_4;
    int one = 1;
    if (d->field_0 != 1 || d->field_1a != 1)
        return t;
    unsigned short len = d->field_c;
    unsigned char *data = (unsigned char *)&d->field_e;
    if (d->field_8 == 6)
        data = (unsigned char *)d;
    else if (len != 1 && len != 2 && len != 3 && len != 4)
        return t;
    unsigned start = (unsigned)sym2->field_28;
    if (len <= start)
        return t;
    data += start;
    unsigned n = 0;
    while (n < len - start && data[n] != 0)
        ++n;
    Tuple *c = Tuple::MakeIntConst(t->type, n);
    Tuple *dst = t->dst;
    Tuple *r = Tuple::MakeUnary(0x510, t->type, Tuple::UnlinkDst(t, dst), c, Tuple::InsertAfter, t);
    if (((1u << dst->kind) & 6) != 0) {
        tagSYM *s = (tagSYM *)dst->field_24;
        if (*(void **)((char *)s + 0x18)) {
            if (*(int *)((char *)*(void **)((char *)s + 0xc) + 0x10))
                SymSetSyDef(s, r);
            else
                *(Tuple **)((char *)s + 0x18) = r;
        }
    }
    GoptUnlinkAndFreeArgs(t);
    GoptRemove(t);
    return r;
}

// Local copy propagation over the instructions of the first block.
// @ 0x100623b0 open 67% other: the compiler merges the two copy-opcode checks and keeps the sentinel in a different register
void __fastcall GoptLocalCopyPropagation(tagFUNC *func)
{
    struct Func { char pad[8]; struct Graph { tagBLOCK *first; } *graph; };
    Func *f = (Func *)func;
    tagBLOCK *blk = f->graph->first;
    Tuple *end = (Tuple *)((char *)blk + 0x20);
    for (Tuple *t = ((Tuple *)((char *)blk + 0x1c))->next; t != end;) {
        Tuple *next = t->next;
        switch (t->opcode) {
        case 0x512:
            if (!GoptLocalForwardCopyPropagation(t))
                GoptLocalReverseCopyPropagation(t);
            break;
        case 0x517: {
            tagSYM *sym = (tagSYM *)t->src;
            while (sym) {
                if (HasVolatile((Tuple *)sym))
                    break;
                sym = (tagSYM *)sym->field_4;
            }
            t->opcode = MapOpcode(0x511);
            break;
        }
        case 0x510: {
            tagSYM *sym = (tagSYM *)t->src;
            if (sym && Read_field_a(sym) == 7)
                break;
            Tuple *d = t->dst;
            if (((1u << d->kind) & 6) && *(int *)((char *)Read_field_24(d) + 0x18))
                t->opcode = MapOpcode(0x510);
            break;
        }
        }
        t = next;
    }
}

// Reverse copy propagation: replace a copy's destination with its source when the two are compatible.
// @ 0x10064210 open 81% other: the compiler keeps the source and destination in different registers and merges the two failure tails
unsigned char __fastcall GoptLocalReverseCopyPropagation(Tuple *t)
{
    Tuple *src = t->src;
    if (Read_kind(src) != 1)
        return 0;
    Tuple *old = t->dst;
    if (((1u << Read_kind(old)) & 6) == 0)
        return 0;
    tagSYM *sym = (tagSYM *)old->field_24;
    if (!sym || !*(int *)((char *)sym + 0x18))
        return 0;
    Tuple *prev = (Tuple *)sym->field_24;
    if (!prev)
        return 0;
    if (!(*(int *)((char *)prev + 0x18) && *(int *)((char *)*(void **)((char *)prev + 0xc) + 0x10)))
        return 0;
    if (!IsCompatibleWith(&t->type, &prev->type))
        return 0;
    if (Read_kind(prev) != 0xc)
        return 0;
    Tuple *use = (Tuple *)prev->dst;
    Tuple *s2 = (Tuple *)use->field_24;
    if (Read_kind(s2) == 1 && (void *)s2 == *(void **)((char *)use + 0x28) && use == (Tuple *)s2) {
        Tuple *r = ReplaceDst(prev, use, old);
        Tuple *base = (Tuple *)r->field_24;
        if (*(int *)((char *)base + 0x18)) {
            if (*(int *)((char *)*(void **)((char *)base + 0xc) + 0x10) != 0)
                SymSetSyDef((tagSYM *)*(void **)((char *)base + 0xc), prev);
            else
                *(Tuple **)((char *)base + 0x18) = prev;
            ChangeLeafType(prev, r, t->type);
        }
        TupleRemove::Remove(t, 0);
        if (!*(int *)((char *)s2 + 0x3c) && !*(int *)((char *)s2 + 0x48))
            SymFree((tagSYM *)s2);
        return 1;
    }
    return Tuple::FindPrevInstrBB(t) == prev ? 1 : 0;
}

// Optimise one natural loop: compute the available expressions leaving it and update the ones that changed.
// @ 0x1015c3a0 open other: the compiler keeps the live-out set and the block walk in different registers and merges the two free paths
void __fastcall GoptOptimizeLoop(tagLOOP *loop, tagFUNC *func)
{
    struct Loop { char pad[0x14]; tagBLOCK *subLoops; void *lastAvail; void *avail; };
    Loop *l = (Loop *)loop;
    if (!l->subLoops) {
        GoptOptimizeLoopHelper(loop, func);
        return;
    }
    tagBV *out = GoptCountLoopAvailOut(loop);
    tagBLOCK *last = LoptGetLastBlock(loop);
    tagBV *avail = SbvCreateFrom((tagBV *)*(void **)((char *)last + 0x54));
    bool stop = false;
    for (tagBLOCK *sub = l->subLoops; sub && !stop; sub = *(tagBLOCK **)((char *)sub + 0x10)) {
        GdfAvailableExpressions(LoptGetLastBlock(sub), last);
        tagBV *cur = GoptCountLoopAvailOut(sub);
        tagBV *diff = SbvCreateFrom(cur);
        SbvMinus(diff, out);
        if (*(int *)diff == 0) {
            SbvMinus(avail, cur);
        } else {
            tagBLOCK *b = *(tagBLOCK **)((char *)sub + 0x1c);
            if (!b)
                b = *(tagBLOCK **)((char *)sub + 0x18);
            for (tagBLOCK *q = b; q && !stop; q = (tagBLOCK *)((char *)q + 0x18)) {
                if (*(int *)q == 0) {
                    tagBLOCK *r = (tagBLOCK *)((char *)q + 0x1c);
                    if (r) {
                        if (*(int *)((char *)func + 0xb8) <= *(int *)((char *)r + 0xb8))
                            GdfUpdateRangeAvail(q, r);
                        else
                            stop = true;
                    } else {
                        stop = true;
                    }
                }
            }
        }
        SbvFree(diff);
        SbvFree(cur);
    }
    SbvFree(avail);
    SbvFree(out);
}

// IndirMap::AddIndir: record the bit vector of indirect definitions for a tuple.
// @ 0x100cee50 open layout: the original moves the insertion of a fresh map entry to the cold area
struct IndirMap {
    void AddIndir(Tuple *t);
    void *table;
};

void IndirMap::AddIndir(Tuple *t)
{
    tagSYM *sym = (tagSYM *)t->src;
    unsigned bit = sym->field_20;
    unsigned chunk = bit & ~63u;
    tagBV *bv = 0;
    void *entry = *(void **)table;
    while (entry && *(unsigned char *)((char *)entry + 0xd) != 0 && *(unsigned *)((char *)entry + 0x10) < bit)
        entry = *(void **)((char *)entry + 8);
    if (entry && *(unsigned *)((char *)entry + 0x10) == bit)
        bv = *(tagBV **)((char *)entry + 0x10);
    else {
        bv = BvAllocPbv(Mempool_13);
        *(unsigned char *)((char *)bv + 4) = 0xd;
    }
    if (!bv)
        return;
    tagSBV *node = bv->head;
    if (node) {
        while (node->firstBit < chunk)
            node = node->next;
        if (node && node->firstBit == chunk) {
            node->low |= (unsigned)BIT_masks[bit & 63];
            node->high |= (unsigned)g_100013b4[bit & 63];
        }
    } else {
        node = SbvAlloc(bv);
        node->firstBit = chunk;
        node->next = bv->head;
        node->low |= (unsigned)BIT_masks[bit & 63];
        node->high |= (unsigned)g_100013b4[bit & 63];
        bv->head = node;
    }
}
