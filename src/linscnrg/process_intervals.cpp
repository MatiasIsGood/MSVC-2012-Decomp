// build: /O2
// Linear scan runs independently for each of the three machine register classes.
#include "tuple.h"
#include <string.h>

typedef unsigned __int64 BitWord;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    int pool : 8;
    unsigned bitCount : 24;
};
extern const BitWord BIT_masks[], BIT_clear_masks[];
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvClrBit(tagBV *, unsigned long);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

struct tagLSRAINTERVAL;
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char kind, flags;
    tagSYM *base;
    tagSYM *part;
    char pad_14[0xc];
    unsigned long number, size;
    int offset;
    tagSYM *freeNext;
    unsigned char alignment;
    tagSYM *next;
    unsigned index;
    tagLSRAINTERVAL *interval;
    tagSYM *nextGlobal;
    char pad_44[0x20];
};
struct tagBESYMTAB {
    char pad_0[0x2c];
    tagSYM *freeTemps, *freeFrame, *freeGlobals, *freeOther;
    tagSYM *dummy;
    tagBV *frameKeys, *globalKeys, *field_48;
};
struct Position { unsigned number : 29; unsigned flags : 3; };
struct Point { Position pos; unsigned char kind : 3; };
struct tagLSRAINTERVAL {
    union {
        tagSYM *sym;
        tagLSRAINTERVAL *nextKill;
    };
    Point start, end;
    unsigned long regId;
    int assigned;
    int count, capacity;
    Point *refs;
    struct Spill *spills;
    int field_2c;
};
typedef int (__fastcall *Compare)(tagLSRAINTERVAL **, int, int);
struct tagLSRAPRIQ {
    tagLSRAINTERVAL **items;
    int count, capacity;
    Compare compare;
};

struct ThreadState {
    char pad_0[0xed30];
    tagLSRAINTERVAL *kills;
    int physicalDefs;
    char pad_ed38[0xc];
    int symbolCount;
    tagSYM *symbols;
    char pad_ed4c[0x113f4 - 0xed4c];
    tagSYM *regs;
    char pad_113f8[0x11534 - 0x113f8];
    tagBESYMTAB *table;
};
extern __declspec(thread) ThreadState tls_0;
extern TupleType g_103fa330[];
char *getmem(unsigned, unsigned);
int LsraSortStartPt(tagLSRAINTERVAL **, int, int);
int LsraSortEndPt(tagLSRAINTERVAL **, int, int);
void LsraPriQResize(tagLSRAPRIQ *);
tagLSRAINTERVAL *LsraPriQGetTop(tagLSRAPRIQ *);
tagLSRAINTERVAL *LsraPriQPeekTop(tagLSRAPRIQ *);
tagBV *LsraRegInitAvail(tagLSRAINTERVAL *);
void LsraSpillAtInterval(tagLSRAPRIQ *, tagLSRAINTERVAL *, tagLSRAPRIQ *);
void LsraSpillConflictingInterval(tagLSRAPRIQ *, tagLSRAINTERVAL *, tagLSRAPRIQ *);
tagSYM *SymAlloc(unsigned char);
void SSSetBESym(tagSYMBOL *, tagSYM *);
const unsigned long *NColMdGetRegOrder(tagSYM *);
__declspec(noreturn) void assert(const unsigned short *, int);
extern const unsigned short g_1001ada0[];

// The comparisons in sortpoints.cpp are inlined on the common paths here.
// Keep the callback for a queue whose comparison function has changed.
static __forceinline int comparePoints(Point a, Point b)
{
    if (a.pos.number == b.pos.number && a.kind != b.kind) {
        if (a.kind == 3 || a.kind == 2 || b.kind == 4 || b.kind == 5)
            return 1;
        if (b.kind == 3 || b.kind == 2 || a.kind == 4 || a.kind == 5)
            return -1;
        return 0;
    }
    return (int)a.pos.number - (int)b.pos.number;
}

template<bool byEnd>
static __forceinline int compareItems(tagLSRAPRIQ *q, int i, int j)
{
    if (q->compare != (byEnd ? LsraSortEndPt : LsraSortStartPt))
        return q->compare(q->items, i, j);
    tagLSRAINTERVAL *a = q->items[i];
    tagLSRAINTERVAL *b = q->items[j];
    if (a && b) {
        if (byEnd) {
            int order = comparePoints(a->end, b->end);
            return order ? order : comparePoints(b->start, a->start);
        }
        Point x = a->start;
        Point y = b->start;
        if (x.pos.number == y.pos.number && x.kind != y.kind) {
            if (x.kind == 2 || x.kind == 3)
                return 1;
            if (y.kind == 2 || y.kind == 3)
                return -1;
            if (y.kind == 4 || y.kind == 5)
                return 1;
            if (x.kind == 4 || x.kind == 5)
                return -1;
        } else {
            int order = (int)x.pos.number - (int)y.pos.number;
            if (order)
                return order;
        }
        return comparePoints(a->end, b->end);
    }
    return a ? -1 : 1;
}

static __forceinline void init(tagLSRAPRIQ *q, Compare compare)
{
    int capacity = tls_0.symbolCount + tls_0.physicalDefs + 1;
    q->items = (tagLSRAINTERVAL **)getmem(8, capacity * sizeof(tagLSRAINTERVAL *));
    q->capacity = capacity;
    q->compare = compare;
}

static __forceinline void reset(tagLSRAPRIQ *q)
{
    q->count = 0;
    memset(q->items, 0, q->capacity * sizeof(tagLSRAINTERVAL *));
}

template<bool byEnd>
static __forceinline void insert(tagLSRAPRIQ *q, tagLSRAINTERVAL *item)
{
    if (q->capacity == q->count)
        LsraPriQResize(q);
    q->items[q->count] = item;
    int i = q->count++;
    while (i) {
        int parent = (i - 1) / 2;
        if (compareItems<byEnd>(q, parent, i) < 0)
            break;
        tagLSRAINTERVAL *p = q->items[parent];
        q->items[parent] = q->items[i];
        q->items[i] = p;
        i = parent;
    }
}

template<bool byEnd>
static __forceinline tagLSRAINTERVAL *pop(tagLSRAPRIQ *q)
{
    if (!q->count)
        return 0;
    tagLSRAINTERVAL *top = q->items[0];
    q->items[0] = q->items[--q->count];
    int i = 0;
    const int parents = q->count / 2;
    while (i + 1 <= parents) {
        int child = 2 * i + 1;
        if (child + 1 < q->count && compareItems<byEnd>(q, child + 1, child) < 0)
            ++child;
        if (compareItems<byEnd>(q, i, child) < 0)
            break;
        tagLSRAINTERVAL *p = q->items[i];
        q->items[i] = q->items[child];
        q->items[child] = p;
        i = child;
    }
    return top;
}

template<bool physical>
static __forceinline int regClass(TupleType type)
{
    // The three inlined selectors test the frequent type before the switch.
    if (physical) {
        if (type.BaseType() == 12)
            return 1;
    } else if (type.BaseType() == 1) {
        return 0;
    }
    switch (type.BaseType()) {
    case 0: case 1: case 2: case 3: case 6:
        return 0;
    case 5: case 12: case 13: case 14:
        return 1;
    case 15:
        return 2;
    default:
        // Only register types occur here. The other switch entries have no target.
        __assume(0);
    }
}

static __forceinline tagSBV *findNode(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV *n = set->head;
    while (n && n->firstBit < first)
        n = n->next;
    return n && n->firstBit == first ? n : 0;
}

static __forceinline void releaseReg(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &set->head;
    tagSBV *n = *link;
    while (n && n->firstBit < first) {
        link = &n->next;
        n = *link;
    }
    if (!n || n->firstBit != first) {
        n = SbvAlloc(set);
        n->firstBit = first;
        n->next = *link;
        *link = n;
    }
    n->bits |= BIT_masks[bit & 63];
}

static __forceinline bool takeReg(tagBV *set, unsigned long bit)
{
    tagSBV *node = findNode(set, bit);
    if (!node)
        return false;
    BitWord old = node->bits;
    BitWord mask = BIT_masks[bit & 63];
    node->bits = old & ~mask;
    if (!node->bits)
        SbvFreeNode(set, node);
    return (old & mask) != 0;
}

// Encode the ceiling power of two as its exponent plus one.
static __forceinline unsigned char alignmentCode(unsigned size)
{
    unsigned code = 0;
    unsigned n = size * 2 - 1;
    while (n >>= 1)
        ++code;
    return (unsigned char)(code + 1);
}

// The register-order query takes a temporary symbol of the class's representative type.
static __forceinline tagSYM *temporary(TupleType type)
{
    tagSYM *s = SymAlloc(3);
    unsigned size = type.bits & 0xfff;
    s->type = type;
    s->size = size;
    s->kind = 3;
    s->base = s;
    unsigned char align = alignmentCode(size ? size : 8);
    if ((type.BaseType() == 6 || type.BaseType() == 7) && (1LL << (align - 1)) > 8)
        align = alignmentCode(8);
    s->alignment = align;
    return s;
}

static __forceinline void freeSymbol(tagSYM *s)
{
    unsigned char kind = s->kind;
    if (s->symbol)
        SSSetBESym(s->symbol, 0);
    do {
        tagSYM *next = s->part;
        unsigned long number = s->number;
        s->kind = 16;
        switch (kind) {
        case 3:
            s->freeNext = tls_0.table->freeTemps;
            tls_0.table->freeTemps = s;
            break;
        case 4: case 5:
            SbvClrBit(tls_0.table->frameKeys, number);
            s->freeNext = tls_0.table->freeFrame;
            tls_0.table->freeFrame = s;
            break;
        case 7: case 8:
            SbvClrBit(tls_0.table->globalKeys, number);
            SbvClrBit(tls_0.table->field_48, number);
            s->freeNext = tls_0.table->freeGlobals;
            tls_0.table->freeGlobals = s;
            break;
        case 9: case 10: case 11:
            s->freeNext = tls_0.table->freeOther;
            tls_0.table->freeOther = s;
            break;
        default:
            __assume(0);
        }
        s = next;
    } while (s);
}

// @ 0x1009d4b0 open 90% frame: the original aligns esp to eight and reserves 0x5c. The build uses 0x58 and keeps the rare comparison cases inline.
void LsraProcessIntervals(tagFUNC *)
{
    tagLSRAPRIQ pending, active;
    init(&pending, LsraSortStartPt);
    init(&active, LsraSortEndPt);
    for (int cls = 0; cls < 3; ++cls) {
        reset(&active);
        reset(&pending);
        for (tagSYM *s = tls_0.symbols; s; s = s->next)
            if (regClass<false>(s->type) == cls)
                insert<false>(&pending, s->interval);

        // A point kill uses the symbol slot as a link until its class is processed.
        tagLSRAINTERVAL **link = &tls_0.kills;
        for (tagLSRAINTERVAL *k = *link; k; ) {
            tagLSRAINTERVAL *next = k->nextKill;
            if (regClass<true>(tls_0.regs[k->regId].type) == cls) {
                *link = next;
                k->sym = 0;
                insert<false>(&pending, k);
            } else {
                link = &k->nextKill;
            }
            k = next;
        }

        tagLSRAINTERVAL *first = LsraPriQPeekTop(&pending);
        if (!first)
            continue;
        tagBV *available = LsraRegInitAvail(first);
        for (tagLSRAINTERVAL *iv = LsraPriQGetTop(&pending); iv; iv = pop<false>(&pending)) {
            tagLSRAINTERVAL *old = active.count ? active.items[0] : 0;
            while (old) {
                Point start = iv->start;
                Point end = old->end;
                if (!(start.pos.number > end.pos.number ||
                      (start.pos.number == end.pos.number && end.kind != 3 &&
                       start.kind != 4 && start.kind != 5)))
                    break;
                pop<true>(&active);
                releaseReg(available, old->regId);
                old = LsraPriQPeekTop(&active);
            }

            if (iv->regId) {
                // Test the canonical register, then clear the interval's assigned register.
                unsigned long bit = tls_0.regs[iv->regId].base->number;
                tagSBV *node = findNode(available, bit);
                if (!node || !(node->bits & BIT_masks[bit & 63]))
                    LsraSpillConflictingInterval(&active, iv, &pending);
                unsigned long id = iv->regId;
                node = findNode(available, id);
                if (node) {
                    node->bits &= BIT_clear_masks[id & 63];
                    if (!node->bits)
                        SbvFreeNode(available, node);
                }
                tls_0.regs[iv->regId].flags |= 0x10;
            } else {
                tagSBVNEXTPOS pos;
                if (SbvNextEx(available, &pos) == ~0UL) {
                    // The spill helper also inserts the new active interval.
                    LsraSpillAtInterval(&active, iv, &pending);
                    continue;
                }
                tagSYM *temp = temporary(g_103fa330[regClass<false>(iv->sym->type)]);
                const unsigned long *order = NColMdGetRegOrder(temp);
                for (;; ++order) {
                    if (!*order)
                        assert(g_1001ada0, 708);
                    unsigned long id = tls_0.regs[*order].base->number;
                    if (takeReg(available, id)) {
                        freeSymbol(temp);
                        iv->regId = id;
                        tls_0.regs[id].flags |= 0x10;
                        break;
                    }
                }
            }
            insert<true>(&active, iv);
        }
    }
}
