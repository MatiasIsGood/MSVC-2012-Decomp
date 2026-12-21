// The two data-flow sweeps in Globregs. Each visit unions the sets across
// incident edges. A changed boundary requires recomputing the opposite one.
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

struct RegisterState {
    char pad_8[0x450 - 8];
    VectorPools pools;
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

void SbvFreeRemaining(tagBV *, tagSBV *);

struct tagBLOCK;
struct Edge {
    Edge *nextOut;
    Edge *nextIn;
    tagBLOCK *from;
    tagBLOCK *to;
};

struct tagBLOCK {
    tagBLOCK *prev;
    tagBLOCK *next;
    Edge *in;
    Edge *out;
    char pad_10[0x1c];
    tagBV *gen;
    tagBV *use;
    tagBV *kill;
    tagBV *reachIn;
    tagBV *reachOut;
    char pad_40[8];
    tagBV *liveIn;
    tagBV *liveOut;
};

struct tagFG {
    tagBLOCK *last;
    tagBLOCK *first;
};

struct tagFUNC {
    char pad_0[8];
    tagFG *fg;
};

// SbvAlloc refills the free list in batches of ten and returns the first node.
static __forceinline tagSBV *newNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_8.pools.first[pool];
    if (node) {
        tls_8.pools.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_8.pools.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_8.pools.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

static __forceinline tagBV *pooledSet(int pool)
{
    tagBV *bv = tls_8.pools.vectors[pool];
    if (bv) {
        tls_8.pools.vectors[pool] = bv->nextFree;
        bv->head = 0;
    } else {
        bv = (tagBV *)getmem(pool, sizeof(tagBV));
    }
    bv->pool = (signed char)pool;
    return bv;
}

// The initial copy in the backward pass calls SbvAlloc. The copy in the
// union of edge sets has the allocation inlined.
template<bool inlineAlloc>
static __forceinline void copySet(tagBV *dst, tagBV *src)
{
    tagSBV *freeNode = dst->head;
    tagSBV *prev = freeNode;
    for (tagSBV *p = src->head; p; p = p->next) {
        if (freeNode) {
            prev = freeNode;
            freeNode = freeNode->next;
        } else {
            tagSBV *item = inlineAlloc ? newNode(dst) : SbvAlloc(dst);
            if (prev) {
                item->next = prev->next;
                prev->next = item;
            } else {
                item->next = dst->head;
                dst->head = item;
            }
            prev = item;
        }
        prev->firstBit = p->firstBit;
        prev->bits = p->bits;
    }
    while (freeNode) {
        tagSBV *next = freeNode->next;
        SbvFreeNode(dst, freeNode);
        freeNode = next;
    }
}

static __forceinline void mergeEdge(tagBV *dst, tagBV *src)
{
    tagSBV **link = &dst->head;
    tagSBV *left = *link;
    if (!left) {
        copySet<true>(dst, src);
        return;
    }
    tagSBV *right = src->head;
    do {
        if (!right)
            return;
        unsigned long first = right->firstBit;
        if (left->firstBit >= first) {
            if (left->firstBit > first) {
                tagSBV *item = SbvAlloc(dst);
                item->firstBit = first;
                item->next = left;
                *link = item;
                left = item;
            }
            left->bits |= right->bits;
            right = right->next;
        }
        link = &left->next;
        left = *link;
    } while (left);
    for (; right; right = right->next) {
        tagSBV *item = SbvAlloc(dst);
        item->firstBit = right->firstBit;
        item->bits = right->bits;
        *link = item;
        link = &item->next;
    }
}

static __forceinline void retainLive(tagBV *dst, tagBV *live)
{
    tagSBV *right = live->head;
    if (!right) {
        SbvFreeList(dst);
        return;
    }
    tagSBV *left = dst->head;
    while (left) {
        if (!right) {
            SbvFreeRemaining(dst, left);
            break;
        }
        if (left->firstBit == right->firstBit) {
            left->bits &= right->bits;
            tagSBV *next = left->next;
            if (!left->bits)
                SbvFreeNode(dst, left);
            left = next;
            right = right->next;
        } else if (left->firstBit < right->firstBit) {
            tagSBV *next = left->next;
            SbvFreeNode(dst, left);
            left = next;
        } else {
            right = right->next;
        }
    }
}

static __forceinline bool sameSet(tagBV *a, tagBV *b)
{
    tagSBV *right = b->head;
    for (tagSBV *left = a->head; left; left = left->next) {
        if (!right || left->firstBit != right->firstBit || left->bits != right->bits)
            return false;
        right = right->next;
    }
    return right == 0;
}

static __forceinline void transfer(tagBV *dst, tagBV *input, tagBV *kill, tagBV *gen)
{
    SbvCopy(dst, input);
    SbvMinus(dst, kill);
    SbvOr(dst, gen);
}

// @ 0x1016a8c0 open 96% frame: both reserve 0x28 bytes. The first block cursor spills at -0x10 instead of -0x14. The set comparison emits sete and the cold copy paths stay inline.
void GrgPropagateSetsBackwards(tagFUNC *func)
{
    for (tagBLOCK *b = func->fg->first; b; b = b->next) {
        tagBV *src = b->use;
        tagBV *dst = pooledSet(src->pool);
        copySet<false>(dst, src);
        b->liveIn = dst;
        b->liveOut = pooledSet(REGISTER_POOL);
    }

    tagBV *work = newSet();
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = func->fg->first->next; b; b = b->next) {
            releaseNodes(work);
            for (Edge *e = b->out; e; e = e->nextOut)
                mergeEdge(work, e->to->liveIn);
            if (!sameSet(work, b->liveOut)) {
                SbvCopy(b->liveOut, work);
                transfer(b->liveIn, work, b->kill, b->use);
                changed = 1;
            }
        }
    } while (changed == 1);
    SbvFree(work);
}

// @ 0x1016afe0 open 94% frame: both reserve 0x2c bytes. The first cursor spills at -0x18 instead of -0x1c and the scratch set at -0xc instead of -8. The set comparison emits sete.
void GrgPropagateSetsForwards(tagFUNC *func, int restrictToLive)
{
    for (tagBLOCK *b = func->fg->last; b; b = b->prev) {
        b->reachIn = newSet();
        b->reachOut = cloneSet(b->gen);
    }

    tagBV *work = newSet();
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = func->fg->last->prev; b; b = b->prev) {
            releaseNodes(work);
            for (Edge *e = b->in; e; e = e->nextIn)
                mergeEdge(work, e->from->reachOut);
            if (restrictToLive)
                retainLive(work, b->liveIn);
            if (!sameSet(work, b->reachIn)) {
                SbvCopy(b->reachIn, work);
                transfer(b->reachOut, work, b->kill, b->gen);
                changed = 1;
            }
        }
    } while (changed == 1);
    SbvFree(work);
}
