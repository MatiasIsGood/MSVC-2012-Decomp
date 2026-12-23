// Adds each pair's vector to the entries of every expression that its index touches (hash.obj).
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

// Sparse vectors, as in src/bitvect/storage.h.
typedef unsigned __int64 BitWord;
char *getmem(unsigned pool, unsigned bytes);

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union {
        BitWord *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
extern __declspec(thread) VectorPools tls_450;

struct tagPASBVPAIR {
    unsigned index;                 // 0x00
    tagBV *data;                    // 0x04
    tagPASBVPAIR *next;             // 0x08
};

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)

unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void SbvOr(tagBV *dst, tagBV *src);
void SbvCopy(tagBV *dst, tagBV *src);
tagSBV *SbvAlloc(tagBV *bv);

extern const BitWord BIT_clear_masks[];
extern __declspec(thread) tagBV **tls_ebc8;
extern __declspec(thread) tagBV **tls_e294;
extern __declspec(thread) tagBV **tls_e298;

// The number of the lowest bit, or -1.
static __forceinline unsigned long LowestBit(BitWord bits)
{
    unsigned long word = (unsigned long)bits, base = 0, bit;
    if (!word) {
        base = 32;
        word = (unsigned long)(bits >> 32);
    }
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    return bit + base;
}

// SbvNextEx for a vector that is already being read.
static __forceinline unsigned long NextBit(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long bit = LowestBit(pos->remaining);
    if (bit == ~0UL)
        return ~0UL;
    bit += pos->node->firstBit;
    pos->remaining &= BIT_clear_masks[bit & 63];
    return bit;
}

// SbvAlloc, inlined: a refill reserves ten nodes and returns the first.
static __forceinline tagSBV *AllocateNode(tagBV *bv)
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

// SbvOr, inlined.
static __forceinline void Or(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        SbvCopy(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *p = *link;
    tagSBV *s = src->head;
    do {
        if (!s)
            return;
        unsigned long base = s->firstBit;
        if (p->firstBit >= base) {
            if (p->firstBit > base) {
                tagSBV *node = AllocateNode(dst);
                node->firstBit = base;
                node->next = p;
                *link = node;
                p = node;
            }
            p->bits |= s->bits;
            s = s->next;
        }
        link = &p->next;
        p = *link;
    } while (p);
    for (; s; s = s->next) {
        tagSBV *node = SbvAlloc(dst);
        node->firstBit = s->firstBit;
        node->bits = s->bits;
        *link = node;
        link = &node->next;
    }
}

// @ 0x101399e0 open 83% layout: the original keeps the test of -1 after the inlined bit scan, reached from its failing path by or esi, -1, where ours jumps past it; esi and edi are saved at the start (shrinkwrap off); the refill of the node pool, the or and the copy of the tail are far blocks
void HshInjectMassiveData(tagPASBVPAIR *pair)
{
    for (; pair; pair = pair->next) {
        unsigned index = pair->index;
        tagBV *data = pair->data;
        if (!tls_ebc8[index])
            continue;
        tagSBVNEXTPOS pos;
        for (unsigned long bit = SbvNextEx(tls_ebc8[index], &pos); bit != ~0UL; bit = NextBit(&pos)) {
            if (tls_e294[bit])
                SbvOr(tls_e294[bit], data);
            Or(tls_e298[bit], data);
        }
    }
}
