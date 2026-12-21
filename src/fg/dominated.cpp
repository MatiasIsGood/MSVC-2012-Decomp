// build: /O2
// Transpose the dominator sets by walking every bit of each input.
// The first call starts the iterator. Later steps are inlined.
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
struct tagBV {
    union { BitWord *words; tagBV *nextFree; };
    int pool : 8;
    unsigned bitCount : 24;
};
struct tagBLOCK;
struct tagARC {
    tagARC *nextOut, *nextIn;
    tagBLOCK *source, *destination;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[8];
    unsigned char flags;
    char field_19[0x9c - 0x19];
    tagBV *dom, *postDom, *dominated;
    char field_a8[0x10];
    int number;
};
struct tagFLOWGRAPH {
    tagBLOCK *first, *last;
};
extern const BitWord BIT_clear_masks[];
enum tagMEMPOOL { GraphPool = 2 };
struct GraphState8 {
    char field_8[0xdc50 - 8];
    unsigned long count;
};
extern __declspec(thread) GraphState8 tls_8;
#pragma pack(push, 4)
struct tagFBVNEXTPOS {
    BitWord *word;
    BitWord remaining;
    unsigned index;
    tagBV *vector;
};
#pragma pack(pop)
char *getmem(unsigned pool, unsigned bytes);
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
tagBLOCK *FgFindBlock(int);

static __forceinline int NextDominator(tagFBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        unsigned count = pos->vector->bitCount;
        do {
            if (++pos->index * 64 >= count)
                return -1;
            pos->remaining = *++pos->word;
        } while (!pos->remaining);
    }
    unsigned long word = (unsigned long)pos->remaining;
    unsigned base = 0;
    if (!word) {
        word = (unsigned long)(pos->remaining >> 32);
        base = 32;
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return -1;
    bit += base;
    bit += pos->index * 64;
    if (bit >= pos->vector->bitCount)
        return -1;
    pos->remaining &= BIT_clear_masks[bit & 63];
    return bit;
}

// @ 0x100839d0 open 87% layout: rare lookup and linear search blocks are separated
void FgFindDominatedGraph(tagFLOWGRAPH *graph)
{
    for (tagBLOCK *b = graph->first; b; b = b->next) {
        GraphState8 *state = &tls_8;
        __assume(state != 0);
        unsigned bits = state->count;
        tagBV *set = BvAllocPbv(GraphPool);
        set->bitCount = bits;
        set->words = (BitWord *)getmem(GraphPool, ((bits + 63) >> 6) * sizeof(BitWord));
        set->pool = GraphPool;
        b->dominated = set;
    }
    for (tagBLOCK *b = graph->first; b; b = b->next) {
        tagBLOCK *owner = b;
        tagFBVNEXTPOS pos;
        for (int id = FbvNextEx(b->dom, &pos); id != -1; id = NextDominator(&pos)) {
            if (id < owner->number) {
                owner = graph->first;
                while (owner && owner->number != id)
                    owner = owner->next;
            } else {
                while (owner && owner->number < id)
                    owner = owner->next;
                if (!owner || owner->number != id)
                    owner = FgFindBlock(id);
            }
            unsigned bit = b->number;
            owner->dominated->words[bit >> 6] |= BIT_masks[bit & 63];
        }
    }
}
