// build: /O2
// Remove a region from the free intervals of every overlapping physical register.
#include "tuple.h"

struct tagSYM {
    char pad_0[0xc];
    tagSYM *widest;
    tagSYM *nextAlias;
    char pad_14[0xc];
    unsigned index;                                 // 0x20
    int size;
    int offset;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;
    unsigned end;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0xc];
    tagNCOLTUPRGN *ranges;
    char pad_14[0x20];
    unsigned weight;                                // 0x34
};
struct tagNCOLLIFETIME {
    tagNCOLLIFETIME *next;
    tagSYM *sym;
};
struct BlockData {
    char pad_0[0x24];
    unsigned firstPosition;
    char pad_28[0xc];
};

enum { NUM_REGS = 364 };
extern const unsigned long RegAttrib[];
struct ThreadState {
    char pad_0[0xf648];
    BlockData *blocks;
    char pad_f64c[4];
    unsigned *blockOf;
    Tuple **tuples;
    char pad_f658[4];
    tagNCOLTUPRGN **avail;
    char pad_f660[0x30];
    unsigned blockCount;
    char pad_f694[0x3c];
    unsigned *usage;
};
extern __declspec(thread) ThreadState tls_0;

tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
int NColIsNoLoadDef(tagNCOLLIFETIME *, unsigned);
int NColIsLoadPoint(tagNCOLREGION *, unsigned);
char *getmem(unsigned pool, unsigned size);

// The first free range of a register that overlaps [first, last].
static __forceinline tagNCOLTUPRGN *FirstOverlapping(tagSYM *reg, unsigned first, unsigned last)
{
    unsigned block = tls_0.blockOf[first];
    unsigned row = block * NUM_REGS + reg->index;
    tagNCOLTUPRGN *avail = tls_0.avail[row];
    for (++block; block < tls_0.blockCount; ++block) {
        row += NUM_REGS;
        tagNCOLTUPRGN *later = tls_0.avail[row];
        if (later && first <= later->end) {
            if (first > (later->end + avail->start) / 2) {
                // Nearer from behind.
                tagNCOLTUPRGN *found = 0;
                for (; later && later->end >= first; later = later->prev)
                    if (later->start <= last)
                        found = later;
                return found;
            }
            break;
        }
    }
    for (; avail; avail = avail->next) {
        if (avail->start > last)
            return 0;
        if (avail->end >= first)
            return avail;
    }
    return 0;
}

static __forceinline int Overlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

// Match register or symbol leaves by storage overlap, including subregisters.
static __forceinline Tuple *FindOperand(Tuple *p, tagSYM *sym)
{
    for (; p; p = p->next)
        if (((1u << (p->kind & 31)) & 6) &&
            (p->sym == sym || (p->sym->widest == sym->widest && Overlap(p->sym, sym))))
            return p;
    return 0;
}

static __forceinline int Control(Tuple *t)
{
    return (1u << (t->kind & 31)) & 0xa0000;
}

static __forceinline void InsertBetween(tagNCOLTUPRGN *node, tagNCOLTUPRGN *before, tagNCOLTUPRGN *after)
{
    before->next = node;
    node->prev = before;
    node->next = after;
    after->prev = node;
}

// Each block points to the predecessor of its first free interval.
static __forceinline void Reindex(tagNCOLTUPRGN *before, tagNCOLTUPRGN *after, unsigned reg)
{
    while (before != after) {
        tagNCOLTUPRGN *next = before->next;
        unsigned last = tls_0.blockOf[next->start];
        for (unsigned block = tls_0.blockOf[before->start] + 1; block <= last; ++block)
            tls_0.avail[block * NUM_REGS + reg] = before;
        before = next;
    }
}

// @ 0x1006b120 open 87% regalloc: register alias extents held in registers, block count hoisted and frame 0x38 vs 0x34
void NColUpdatePhysregAvail(tagSYM *reg, tagNCOLREGION *region, tagNCOLLIFETIME *life, int reserveStart, int)
{
    unsigned index = MscGetCorrespondingXMMRegister(reg, 0)->index;
    // A saturated use weight remains saturated on subsequent allocations.
    if ((RegAttrib[index] & 1) && tls_0.usage[index] != 0x7fffffff) {
        if (region->weight == 0x7fffffff)
            tls_0.usage[index] = region->weight;
        else
            tls_0.usage[index] += region->weight;
    }
    tagSYM *sym = life->sym;
    for (tagNCOLTUPRGN *range = region->ranges; range; range = range->next) {
        unsigned last = range->end;
        unsigned first = range->start;
        for (tagSYM *alias = reg->widest; alias; alias = alias->nextAlias) {
            if (!Overlap(alias, reg))
                continue;
            tagNCOLTUPRGN *free = FirstOverlapping(alias, first, last);
            if (!free)
                continue;
            do {
                unsigned start = free->start;
                unsigned end = free->end;
                tagNCOLTUPRGN *after = free->next;
                tagNCOLTUPRGN *before = free->prev;
                before->next = after;
                after->prev = before;
                tagNCOLTUPRGN *left = before;
                // Reuse the removed node for either fragment. Only a split needs a new node.
                if (start < first) {
                    free->start = start;
                    Tuple *t = tls_0.tuples[first];
                    if (reserveStart || !(t->flags & TUPLE_IS_INSTR) || FindOperand(t->src, sym) ||
                        Control(t) || (FindOperand(t->dst, sym) && !NColIsNoLoadDef(life, first)) ||
                        NColIsLoadPoint(region, first))
                        free->end = first - 1;
                    else
                        free->end = first;
                    InsertBetween(free, left, after);
                    left = free;
                    free = 0;
                }
                if (end > last) {
                    if (!free)
                        free = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
                    Tuple *t = tls_0.tuples[last];
                    if (!(t->flags & TUPLE_IS_INSTR) || FindOperand(t->dst, sym) || Control(t) ||
                        (range->next && range->next->start <= last + 1 &&
                         tls_0.blocks[tls_0.blockOf[last + 1]].firstPosition == last + 1))
                        free->start = last + 1;
                    else
                        free->start = last;
                    free->end = end;
                    InsertBetween(free, left, after);
                }
                Reindex(before, after, alias->index);
                free = after;
            } while (free->start <= last);
        }
    }
}
