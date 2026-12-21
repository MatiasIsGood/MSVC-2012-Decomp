// Coalesce multiple PAS leaves on each side of an instruction.
#include "tuple.h"
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
enum tagMEMPOOL : int;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
    int pool : 8;
    unsigned bitCount : 24;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
};
extern __declspec(thread) VectorPools tls_450;
char *getmem(unsigned pool, unsigned bytes);

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFreeList(tagBV *);
void BvFreePbv(tagBV *);
unsigned ItfGenAggregatePasIndex(tagBV *, int, int *);

// The sparse insertion and pool refill are inline in this scan.
static __forceinline void addIndex(tagBV *bv, unsigned index)
{
    unsigned first = index & ~63U;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node && node->firstBit < first) {
        link = &node->next;
        node = *link;
    }
    if (!node || node->firstBit != first) {
        int pool = bv->pool;
        node = tls_450.first[pool];
        if (node) {
            tls_450.first[pool] = node->next;
        } else {
            node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
            tagSBV *item = node + 1, *end = node + 9;
            tls_450.first[pool] = item;
            while (item < end) {
                item->next = item + 1;
                ++item;
            }
            tls_450.last[pool] = end;
            end->next = 0;
        }
        node->next = 0;
        node->bits = 0;
        node->firstBit = first;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[index & 63];
}

// @ 0x100b7e50 open 88% frame: local arrays and saved cursors are assigned different slots during sparse insertion
void ItfMergeLeafPasIndices(Tuple *instr)
{
    tagBV *sets[2];
    unsigned previous[2], sums[2];
    int multiple[2], preserve[2] = {0, 0};
    int sides = 2;
    if (instr->kind == 0x12 && (instr->intrinNum == 0x7a6 || instr->intrinNum == 0x7a7))
        sides = 1;

    for (int i = 0; i < sides; ++i) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)0);
        multiple[i] = 0;
        previous[i] = sums[i] = 0;
        bv->pool = 0;
        sets[i] = bv;
        for (Tuple *p = i ? instr->src : instr->dst; p; p = p->next) {
            if (p->kind == KIND_PAS) {
                addIndex(bv, p->field_24);
                sums[i] += p->field_24;
                if (previous[i])
                    multiple[i] = 1;
                previous[i] = p->field_24;
            }
        }
    }
    if (multiple[0]) {
        for (Tuple *p = instr->dst; p; p = p->next)
            if (p->kind == KIND_PAS && (p->operandFlags & 0x100))
                preserve[0] = 1;
    }
    if (sides > 1 && multiple[1]) {
        for (Tuple *p = instr->src; p; p = p->next)
            if (p->kind == KIND_PAS && (p->operandFlags & 0x100))
                preserve[1] = 1;
    }

    for (int i = 0; i < sides; ++i) {
        if (!multiple[i] || preserve[i])
            continue;
        for (Tuple *p = i ? instr->src : instr->dst; p;) {
            Tuple *next = p->next;
            if (p->kind == KIND_PAS) {
                (i ? Tuple::UnlinkSrc : Tuple::UnlinkDst)(instr, p);
                Tuple::Free(p);
            }
            p = next;
        }

        tagBV *bv = sets[i];
        int retained;
        unsigned aggregate = ItfGenAggregatePasIndex(bv, sums[i], &retained);
        if (!retained && bv) {
            SbvFreeList(bv);
            BvFreePbv(bv);
        }
        (i ? Tuple::AppendSrcSymSet : Tuple::AppendDstSymSet)(instr, aggregate);
    }
}
