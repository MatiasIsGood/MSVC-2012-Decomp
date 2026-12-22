// Reaching definitions for the interference pass. The sparse lists use the same
// pool layout as bitvect/storage.h. Local helpers mirror the inlined operations.
#include "internal.h"

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    int pool : 8;
    unsigned bitCount : 24;
};
struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
extern __declspec(thread) VectorPools tls_450;
extern const unsigned __int64 BIT_masks[];

char *__fastcall getmem(unsigned, unsigned);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
tagSBV *__fastcall SbvAlloc(tagBV *);
void __fastcall SbvFreeNode(tagBV *, tagSBV *);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvAnd(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
void __fastcall SbvCopy(tagBV *, tagBV *);
unsigned char __fastcall SbvCmp(tagBV *, tagBV *);

static __forceinline tagBV *NewSet(int pool)
{
    tagBV *bv = tls_450.vectors[pool];
    if (bv) {
        tls_450.vectors[pool] = bv->nextFree;
        bv->head = 0;
    } else {
        bv = (tagBV *)getmem(pool, sizeof(tagBV));
    }
    bv->pool = pool;
    return bv;
}

static __forceinline tagSBV *TakeNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_450.first[pool];
    if (node) {
        tls_450.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_450.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_450.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

static __forceinline void EmptySet(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (tls_450.first[pool])
            tls_450.last[pool]->next = bv->head;
        else
            tls_450.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls_450.last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

// The initial copy of GEN calls SbvAlloc. The working copies inline it.
template<bool inlineAlloc>
static __forceinline void CopySet(tagBV *dst, tagBV *src)
{
    tagSBV *available = dst->head;
    tagSBV *out = available;
    for (tagSBV *node = src->head; node; node = node->next) {
        if (!available) {
            tagSBV *fresh = inlineAlloc ? TakeNode(dst) : SbvAlloc(dst);
            if (out) {
                fresh->next = out->next;
                out->next = fresh;
            } else {
                fresh->next = dst->head;
                dst->head = fresh;
            }
            out = fresh;
        } else {
            out = available;
            available = available->next;
        }
        out->firstBit = node->firstBit;
        out->bits = node->bits;
    }
    while (available) {
        tagSBV *next = available->next;
        SbvFreeNode(dst, available);
        available = next;
    }
}

template<bool inlineAlloc>
static __forceinline tagBV *CloneSet(tagBV *src)
{
    tagBV *copy = NewSet(src->pool);
    CopySet<inlineAlloc>(copy, src);
    return copy;
}

struct SymbolDefSets {
    tagBV *definitions;
};

static __forceinline tagBV *SymbolDefinitions(tagSYM *sym)
{
    return ((SymbolDefSets *)sym->field_38)->definitions;
}

// @ 0x100d0950 forced 0,1,3,4,7,8,10,11,12,13,14,20,22,23,25,26,27,30,31,32,34,37,35,39,38,40,41,42,43,44,21,36,5,6~,9,33,15,16,17,18,19,2/24,28,29
tagBV *__fastcall SymReachingDefs(tagSYM *sym, tagBV *reaching)
{
    tagBV *result = NewSet(9);
    for (tagSYM *p = sym->field_c; p; p = (tagSYM *)p->field_10) {
        if (sym == p || (sym->field_28 < p->field_28 + p->field_24 &&
                         p->field_28 < sym->field_28 + sym->field_24)) {
            tagBV *defs = CloneSet<true>(SymbolDefinitions(p));
            SbvAnd(defs, reaching);
            SbvOr(result, defs);
            EmptySet(defs);
            int pool = defs->pool;
            defs->nextFree = tls_450.vectors[pool];
            tls_450.vectors[pool] = defs;
        }
    }
    return result;
}

struct DEFINFO {
    tagSYM *sym;
    unsigned field_4;
    tagBV *field_8;
    unsigned field_c;
    Tuple *instruction;
    unsigned field_14;
};

struct PredEdge {
    unsigned field_0;
    PredEdge *next;
    tagBLOCK *from;
};
struct tagBLOCK {
    tagBLOCK *next;
    unsigned field_4;
    PredEdge *preds;
    char pad_c[8];
    tagBLOCK *nextDfo;
    unsigned field_18;
    Tuple *first;
    Tuple *last;
    char pad_24[8];
    tagBV *gen;
    unsigned field_30;
    tagBV *kill;
    tagBV *in;
    tagBV *out;
    char pad_40[8];
    tagBV *initialIn;
    tagBV *initialOut;
    char pad_50[0x68];
    int order;
};
struct tagGRAPH {
    tagBLOCK *first;
    char pad_4[8];
    tagBLOCK *firstDfo;
};
struct tagFUNC {
    char pad_0[8];
    tagGRAPH *graph;
};
struct SymbolEntry {
    tagSYM sym;
    char pad_40[0x24];
};
struct SymbolChunk {
    SymbolChunk *next;
    SymbolEntry *end;
    unsigned field_8;
};
struct SymbolTable {
    char pad_0[0x10];
    SymbolChunk *chunks;
};
extern __declspec(thread) SymbolTable *tls_11534;
void __fastcall GrInitDFOWalk(tagGRAPH *);

static __forceinline void GenerateDef(tagBV *set, unsigned index)
{
    unsigned long first = index & ~63UL;
    tagSBV **link = &set->head;
    tagSBV *word = *link;
    while (word) {
        if (word->firstBit >= first)
            break;
        link = &word->next;
        word = *link;
    }
    if (!word || word->firstBit != first) {
        word = SbvAlloc(set);
        word->firstBit = first;
        word->next = *link;
        *link = word;
    }
    word->bits |= BIT_masks[index & 63];
}

static __forceinline void SubtractDefs(tagBV *dst, tagBV *mask)
{
    tagSBV *out = dst->head;
    tagSBV *kill = mask->head;
    while (out && kill) {
        if (out->firstBit < kill->firstBit) {
            out = out->next;
        } else if (out->firstBit > kill->firstBit) {
            kill = kill->next;
        } else {
            out->bits &= ~kill->bits;
            kill = kill->next;
            if (!out->bits) {
                tagSBV *word = out;
                out = out->next;
                SbvFreeNode(dst, word);
            } else {
                out = out->next;
            }
        }
    }
}

static __forceinline void MergeDefs(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        CopySet<true>(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *word = *link;
    tagSBV *add = src->head;
    while (word && add) {
        unsigned long first = add->firstBit;
        if (word->firstBit >= first) {
            if (word->firstBit > first) {
                tagSBV *newWord = SbvAlloc(dst);
                newWord->next = word;
                newWord->firstBit = first;
                *link = word = newWord;
            }
            word->bits |= add->bits;
            add = add->next;
        }
        link = &word->next;
        word = *link;
    }
    for (; add; add = add->next) {
        word = SbvAlloc(dst);
        word->firstBit = add->firstBit;
        word->bits = add->bits;
        *link = word;
        link = &word->next;
    }
}

static __forceinline unsigned char SameDefs(tagBV *a, tagBV *b)
{
    tagSBV *right = b->head;
    for (tagSBV *left = a->head; left; left = left->next) {
        if (!right || left->firstBit != right->firstBit || left->bits != right->bits)
            return false;
        right = right->next;
    }
    if (right)
        return false;
    return true;
}

#pragma optimize("t", on)
// @ 0x100561f0 open 87% layout: loop placement and cold paths in the inlined sparse copies
DEFINFO *__fastcall ComputeReachingDefs(tagFUNC *func, unsigned firstDef, unsigned count)
{
    tagBLOCK *entry = func->graph->first;
    DEFINFO *defs = (DEFINFO *)getmem(8, count * sizeof(DEFINFO));
    for (tagBLOCK *block = entry; block; block = block->next) {
        block->gen = NewSet(9);
        block->kill = NewSet(9);
        if (block == entry) {
            for (unsigned i = 1; i < firstDef; ++i)
                GenerateDef(block->gen, i);
        }

        // A write removes earlier definitions only for ranges it covers completely.
        for (Tuple *t = block->first; ; t = t->next) {
            if (t->flags & TUPLE_IS_INSTR) {
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    if (!dst->ud_link)
                        continue;
                    tagSYM *sym = dst->sym;
                    for (tagSYM *p = sym->field_c; p; p = (tagSYM *)p->field_10) {
                        if (sym->field_28 <= p->field_28 &&
                            sym->field_28 + sym->field_24 >= p->field_28 + p->field_24) {
                            tagBV *set = SymbolDefinitions(p);
                            SbvMinus(block->gen, set);
                            SbvOr(block->kill, set);
                        }
                    }
                    // At this point the operand's use-def slot holds a definition number.
                    GenerateDef(block->gen, (unsigned)dst->ud_link);
                    defs[(unsigned)dst->ud_link].instruction = t;
                    defs[(unsigned)dst->ud_link].sym = sym;
                }
            }
            if (t == block->last)
                break;
        }
    }

    GrInitDFOWalk(func->graph);
    int order = 0;
    for (tagBLOCK *b = func->graph->firstDfo; b; b = b->nextDfo)
        b->order = order++;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        b->in = NewSet(9);
        b->out = CloneSet<false>(b->gen);
    }

    // Seed the solution using only predecessors earlier in depth-first order.
    tagBV *incoming = BvAllocPbv((tagMEMPOOL)9);
    incoming->pool = 9;
    for (tagBLOCK *b = func->graph->firstDfo; b; b = b->nextDfo) {
        int here = b->order;
        EmptySet(incoming);
        for (PredEdge *pred = b->preds; pred; pred = pred->next) {
            if (pred->from->order < here)
                SbvOr(incoming, pred->from->out);
        }
        if (!SbvCmp(incoming, b->in)) {
            CopySet<true>(b->in, incoming);
            tagBV *gen = b->gen;
            tagBV *kill = b->kill;
            tagBV *out = b->out;
            CopySet<true>(out, incoming);
            SubtractDefs(out, kill);
            SbvOr(out, gen);
        }
    }

    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        b->initialIn = CloneSet<true>(b->in);
        b->initialOut = CloneSet<true>(b->out);
    }

    // Include back edges until the incoming sets stabilize.
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = func->graph->firstDfo; b; b = b->nextDfo) {
            EmptySet(incoming);
            for (PredEdge *pred = b->preds; pred; pred = pred->next)
                MergeDefs(incoming, pred->from->out);
            if (!SameDefs(incoming, b->in)) {
                SbvCopy(b->in, incoming);
                tagBV *gen = b->gen;
                tagBV *kill = b->kill;
                tagBV *out = b->out;
                SbvCopy(out, incoming);
                SbvMinus(out, kill);
                SbvOr(out, gen);
                changed = 1;
            }
        }
    } while (changed == 1);
    SbvFree(incoming);

    unsigned index = 1;
    for (SymbolChunk *chunk = tls_11534->chunks; chunk; chunk = chunk->next) {
        for (SymbolEntry *item = (SymbolEntry *)(chunk + 1); item < chunk->end; ++item) {
            if (item->sym.byte_8 != 0x10 && (item->sym.field_8 & 0x800))
                defs[index++].sym = &item->sym;
        }
    }
    return defs;
}
#pragma optimize("", on)
