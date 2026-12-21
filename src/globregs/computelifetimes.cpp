// build: /O2
// Number lifetimes while walking the block list and the tuples in reverse.
// The register pass uses both candidate numbers and lifetime numbers here.
#include "tuple.h"

typedef unsigned __int64 BitWord;
enum tagMEMPOOL { REGISTER_POOL = 9 };

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};

struct Lifetime {
    Lifetime *next;
    tagBV *numbers;
};

// Kind 0xd keeps its chosen register here. The other candidates own
// a list of groups and link through prev and tagSYM::nextLive.
struct Candidate {
    unsigned long number;
    tagBV *aliases;
    int field_8;
    union { Lifetime *groups; tagSYM *reg; };
    tagSYM *prev;
    int current;
};

struct PasMember {
    PasMember *next;
    tagSYM *sym;
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    char pad_9[3];
    tagSYM *first;
    tagSYM *next;
    char pad_14[0x10];
    int size;
    int offset;
    char pad_2c[8];
    tagSYM *nextLive;
    union { Candidate *candidate; PasMember *members; };
    tagSYM *base;
    char pad_40[0x24];
};

struct SymbolPage {
    SymbolPage *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};

struct SymbolTable {
    char pad_0[0x10];
    SymbolPage *pages;
};

struct PasEntry {
    unsigned index;
    char pad_4[12];
};

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *from;
};

struct LoopInfo {
    char pad_0[0x38];
    tagBV *refs;
};

struct tagBLOCK {
    tagBLOCK *prev;
    tagBLOCK *next;
    tagARC *in;
    char pad_c[0x10];
    Tuple *stop;
    Tuple *last;
    char pad_24[8];
    tagBV *gen;
    tagBV *use;
    tagBV *kill;
    tagBV *reachIn;
    tagBV *reachOut;
    tagBV *numbersIn;
    tagBV *numbersOut;
    tagBV *liveIn;
    tagBV *liveOut;
    char pad_50[0x5c];
    LoopInfo *loop;
};

static_assert(sizeof(tagSYM) == 0x64, "symbol table stride");
static_assert(sizeof(tagSBV) == 0x10, "sparse node stride");

struct RegisterState {
    char pad_8[0x450 - 8];
    VectorPools pools;
    char pad_684[0xdf34 - 0x684];
    tagSYM dummy;
    char pad_df98[0xebf0 - 0xdf98];
    PasMember **pas;
    char pad_ebf4[0xec1c - 0xebf4];
    PasEntry *indices;
    char pad_ec20[0xec30 - 0xec20];
    tagSYM *firstPas;
    tagSYM *secondPas;
    char pad_ec38[0xec48 - 0xec38];
    unsigned pasCount;
    char pad_ec4c[0x11534 - 0xec4c];
    SymbolTable *symbols;
};
extern __declspec(thread) RegisterState tls_8;

char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);
void SbvFreeList(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);

static __forceinline tagBV *newSet(tagMEMPOOL pool = REGISTER_POOL)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = (signed char)pool;
    return bv;
}

static __forceinline tagBV *cloneSet(tagBV *src)
{
    tagBV *bv = newSet((tagMEMPOOL)src->pool);
    SbvCopy(bv, src);
    return bv;
}

static __forceinline void releaseNodes(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (tls_8.pools.first[pool])
            tls_8.pools.last[pool]->next = bv->head;
        else
            tls_8.pools.first[pool] = bv->head;
        for (tagSBV *p = bv->head; p; p = p->next) {
            if (!p->next) {
                tls_8.pools.last[pool] = p;
                break;
            }
        }
        bv->head = 0;
    }
}

extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

void SbvAnd(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
void SbvSetAll(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
tagSBV *SbvAddNode(tagBV *, tagSBV *);
tagSBV *SbvGetOrAddNode(tagBV *, unsigned long);
int NewLifetime(tagSYM *, int);
tagSYM *AddSymToList(tagSYM *, tagSYM *);
tagSYM *SetUpSyms(tagSYM *, tagBV *, tagBV *, int *);

static __forceinline void recycleVector(tagBV *bv)
{
    int pool = bv->pool;
    bv->nextFree = tls_8.pools.vectors[pool];
    tls_8.pools.vectors[pool] = bv;
}

static __forceinline void freeSet(tagBV *bv)
{
    if (bv) {
        releaseNodes(bv);
        recycleVector(bv);
    }
}

static __forceinline void copyNodes(tagBV *dst, tagBV *src)
{
    tagSBV *node = dst->head;
    tagSBV *prev = node;
    for (tagSBV *p = src->head; p; p = p->next) {
        if (node) {
            prev = node;
            node = node->next;
        } else {
            prev = SbvAddNode(dst, prev);
        }
        prev->firstBit = p->firstBit;
        prev->bits = p->bits;
    }
    while (node) {
        tagSBV *next = node->next;
        SbvFreeNode(dst, node);
        node = next;
    }
}

static __forceinline tagSBV *findNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV *node = bv->head;
    while (node && node->firstBit < first)
        node = node->next;
    return node && node->firstBit == first ? node : 0;
}

static __forceinline void clearBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = findNode(bv, bit);
    if (node) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (!node->bits)
            SbvFreeNode(bv, node);
    }
}

static __forceinline tagSBV *ensureNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void setBit(tagBV *bv, unsigned long bit)
{
    ensureNode(bv, bit)->bits |= BIT_masks[bit & 63];
}

static __forceinline void markBit(tagBV *bv, unsigned long bit)
{
    SbvGetOrAddNode(bv, bit)->bits |= BIT_masks[bit & 63];
}

static __forceinline bool anyCommon(tagBV *a, tagBV *b)
{
    tagSBV *right = 0;
    if (a->head && b->head) {
        for (tagSBV *left = a->head; left; left = left->next) {
            unsigned long first = left->firstBit;
            if (first < b->head->firstBit) {
                right = 0;
            } else {
                if (!right)
                    right = b->head;
                while (right && right->firstBit != first)
                    right = right->next;
            }
            if (right && (left->bits & right->bits))
                return true;
        }
    }
    return false;
}

// Keep the candidate bits in the live sets. The other bits remain available
// in the old reaching-set slots until every block has been visited.
static __forceinline void partitionSets(tagBLOCK *first, int count)
{
    tagBV *mask = newSet();
    SbvSetAll(mask, count);
    for (tagBLOCK *b = first; b; b = b->next) {
        if (!b->reachIn) {
            b->reachIn = newSet();
            b->reachOut = newSet();
            b->use = newSet();
            b->kill = newSet();
        } else {
            freeSet(b->gen);
            b->gen = 0;
            SbvFreeList(b->use);
            SbvFreeList(b->kill);
        }
        copyNodes(b->reachIn, b->liveIn);
        SbvMinus(b->reachIn, mask);
        SbvAnd(b->liveIn, mask);
        copyNodes(b->reachOut, b->liveOut);
        SbvMinus(b->reachOut, mask);
        SbvAnd(b->liveOut, mask);
    }
    SbvFree(mask);
}

static __forceinline void pruneAliases()
{
    for (SymbolPage *page = tls_8.symbols->pages; page; page = page->next) {
        for (tagSYM *sym = page->symbols; sym < page->end; ++sym) {
            if (sym->kind == 0x10 || !sym->candidate || !sym->candidate->aliases)
                continue;
            for (tagSYM *s = sym->first; s; s = s->next) {
                Candidate *c = s->candidate;
                if (c && c->number && !c->field_8)
                    clearBit(sym->candidate->aliases, c->number);
            }
            tagBV *aliases = sym->candidate->aliases;
            if (!aliases->head) {
                // SbvFree inlines its own vector check, then calls SbvFreeList here.
                if (aliases) {
                    SbvFreeList(aliases);
                    recycleVector(aliases);
                }
                sym->candidate->aliases = 0;
            }
        }
    }
}

static __forceinline tagSYM *startLifetime(tagSYM *active, tagSYM *sym, int &number)
{
    Lifetime *lt = (Lifetime *)getmem(8, sizeof(Lifetime));
    lt->numbers = newSet();
    setBit(lt->numbers, number);
    lt->next = sym->candidate->groups;
    sym->candidate->groups = lt;
    sym->candidate->current = number++;
    sym->nextLive = active;
    if (active)
        active->candidate->prev = sym;
    sym->candidate->prev = 0;
    return sym;
}

static __forceinline tagSYM *endLifetime(tagSYM *active, tagSYM *sym)
{
    sym->candidate->current = 0;
    if (sym == active) {
        active = sym->nextLive;
        if (active)
            active->candidate->prev = 0;
    } else {
        sym->candidate->prev->nextLive = sym->nextLive;
        if (sym->nextLive)
            sym->nextLive->candidate->prev = sym->candidate->prev;
    }
    return active;
}

// A write kills the covered aliases, including narrower ones at the same
// displacement. A partial register definition can keep its number active.
// At this stage the tuple slot also used for ud_link holds a lifetime number.
static __forceinline void defineOperands(Tuple *dst, tagBV *use, tagBV *kill, tagSYM *&active, int &number)
{
    for (; dst; dst = dst->next) {
        tagSYM *sym;
        if (dst->kind == KIND_REG) {
            if (dst->reg != &tls_8.dummy)
                continue;
            sym = dst->sym;
            if (sym->base)
                sym = sym->base;
            if (sym->kind == 0xd) {
                dst->reg = sym->candidate->reg;
                dst->ud_link = 0;
                continue;
            }
            if (!sym->candidate->current) {
                number = NewLifetime(sym, number);
                active = AddSymToList(active, sym);
            }
            dst->ud_link = (Tuple *)sym->candidate->current;
            if (!(dst->operandFlags & 15))
                active = endLifetime(active, sym);
            clearBit(use, sym->candidate->number);
            setBit(kill, sym->candidate->number);
        } else if (dst->kind == 2) {
            sym = dst->sym;
            if (sym->candidate && sym->candidate->number) {
                SbvClrBit(use, sym->candidate->number);
                markBit(kill, sym->candidate->number);
            }
        } else {
            continue;
        }

        if (sym->first->next) {
            for (tagSYM *s = sym->first; s; s = s->next) {
                if (sym != s && sym->offset <= s->offset &&
                    sym->offset + sym->size >= s->offset + s->size &&
                    s->candidate && s->candidate->number) {
                    SbvClrBit(use, s->candidate->number);
                    SbvSetBit(kill, s->candidate->number);
                }
            }
        }
    }
}

// A PAS may name the special symbols that stand for a list of members.
// Resume the original PAS after walking that list.
static __forceinline void usePas(unsigned index, tagBV *use, tagBV *loopRefs)
{
    if (index >= tls_8.pasCount)
        index = tls_8.indices[index - tls_8.pasCount].index;
    PasMember *resume = 0;
    PasMember *item = tls_8.pas[index];
    while (item) {
        tagSYM *sym = item->sym;
        if (sym->kind == 0xc) {
            resume = item;
            item = sym->members;
            if (!item) {
                item = resume->next;
                continue;
            }
            sym = item->sym;
        }
        if (sym->candidate && sym->candidate->aliases) {
            SbvOr(use, sym->candidate->aliases);
            if (loopRefs)
                SbvOr(loopRefs, sym->candidate->aliases);
        }
        item = item->next;
        if (!item && resume) {
            item = resume->next;
            resume = 0;
        }
    }
}

static __forceinline void useOperands(Tuple *src, tagBV *use, tagBV *loopRefs, tagSYM *&active, int &number)
{
    for (; src; src = src->next) {
        switch (src->kind) {
        case KIND_REG: {
            if (src->reg != &tls_8.dummy)
                break;
            tagSYM *sym = src->sym;
            if (sym->base)
                sym = sym->base;
            if (sym->kind == 0xd) {
                ++sym->candidate->current;
                src->reg = sym->candidate->reg;
                src->ud_link = 0;
                break;
            }
            if (!sym->candidate->current)
                active = startLifetime(active, sym, number);
            src->ud_link = (Tuple *)sym->candidate->current;
            break;
        }
        case 2: {
            tagSYM *sym = src->sym;
            for (tagSYM *s = sym->first; s; s = s->next) {
                if (s == sym || (sym->offset < s->offset + s->size && s->offset < sym->offset + sym->size)) {
                    if (s->candidate && s->candidate->number && s->candidate->field_8 > 0) {
                        SbvSetBit(use, s->candidate->number);
                        if (loopRefs)
                            SbvSetBit(loopRefs, s->candidate->number);
                    }
                }
            }
            break;
        }
        case 6:
        case KIND_PAS:
            usePas(src->kind == KIND_PAS ? src->field_24 : src->field_28, use, loopRefs);
            break;
        }
    }
}

// The first incoming set is a copy. Later visits coalesce the current
// lifetime with the group already represented at the predecessor.
static __forceinline void joinLifetimes(tagSYM *active, tagBV *out)
{
    for (tagSYM *sym = active; sym; sym = sym->nextLive) {
        Candidate *c = sym->candidate;
        Lifetime **link = &c->groups;
        Lifetime *match = *link;
        while (match && !anyCommon(match->numbers, out))
            match = match->next;
        if (!match) {
            markBit(out, c->current);
            continue;
        }

        tagBV *numbers = match->numbers;
        unsigned long bit = c->current;
        tagSBV *node = findNode(numbers, bit);
        if (node && (node->bits & BIT_masks[bit & 63]))
            continue;
        for (Lifetime **p = link; ; p = &(*p)->next) {
            Lifetime *current = *p;
            if (SbvTestBit(current->numbers, bit)) {
                SbvOr(numbers, (*p)->numbers);
                *p = (*p)->next;
                break;
            }
        }
    }
}

static __forceinline void addAliases(tagBV *use, PasMember *member)
{
    for (; member; member = member->next) {
        Candidate *c = member->sym->candidate;
        if (c && c->aliases)
            SbvOr(use, c->aliases);
    }
}

// @ 0x10057000 open 90% regalloc: the 0x3c frame agrees, but the entry block starts in ebx instead of edi. The build peels the first SbvTestBit in the group search and keeps cold set operations inline.
int ComputeLifetimes(tagBLOCK *entryBlock, int count)
{
    partitionSets(entryBlock, count);
    pruneAliases();

    tagBV *extra = newSet();
    tagSYM *active = 0;
    int number = 1;
    entryBlock->numbersOut = newSet();
    tagBLOCK *b = entryBlock;
    for (;;) {
        tagBV *kill = b->kill;
        tagBV *use = b->use;
        tagBV *loopRefs = b->loop ? b->loop->refs : 0;
        for (Tuple *t = b->last; t != b->stop; t = t->prev) {
            if (t->flags & TUPLE_IS_INSTR) {
                defineOperands(t->dst, use, kill, active, number);
                useOperands(t->src, use, loopRefs, active, number);
            }
        }

        tagBV *in = b->numbersIn = newSet();
        for (tagSYM *s = active; s; s = s->nextLive)
            setBit(in, s->candidate->current);

        tagBLOCK *next = b->next;
        int connected = 0;
        for (tagARC *edge = b->in; edge; edge = edge->nextIn) {
            tagBLOCK *pred = edge->from;
            if (pred == next)
                connected = 1;
            if (!pred->numbersOut)
                pred->numbersOut = cloneSet(in);
            else
                joinLifetimes(active, pred->numbersOut);
        }
        if (!next)
            break;

        if (!connected) {
            for (tagSYM *s = active; s; s = s->nextLive)
                s->candidate->current = 0;
            if (!next->numbersOut)
                next->numbersOut = newSet();
            active = SetUpSyms(0, next->reachOut, next->numbersOut, &number);
        } else if (!SbvCmp(b->reachIn, next->reachOut)) {
            SbvCopy(extra, next->reachOut);
            SbvMinus(extra, b->reachIn);
            active = SetUpSyms(active, extra, next->numbersOut, &number);
        }
        b = next;
    }
    SbvFree(extra);

    tagBV *use = entryBlock->use;
    addAliases(use, tls_8.firstPas->members);
    addAliases(use, tls_8.secondPas->members);
    for (b = entryBlock; b; b = b->next) {
        freeSet(b->reachIn);
        b->reachIn = b->liveIn;
        b->liveIn = 0;
        freeSet(b->reachOut);
        b->reachOut = b->liveOut;
        b->liveOut = 0;
    }
    return number;
}
