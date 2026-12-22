// build: /O2
// Availability relative to the first requested tuple. Both endpoints are included.
#include <string.h>
#include "accessors.h"

CHECKED_READ(next)

#pragma intrinsic(memset)

struct tagSYM;
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
struct tagBV { BitWord *words; };
void FbvZeroAll(tagBV *);
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

static __forceinline void setRange(tagBV *bv, unsigned first, unsigned last)
{
    unsigned count = last - first + 1;
    BitWord *word = bv->words + (first >> 6);
    unsigned startBit = first & 63;
    if ((first >> 6) == (last >> 6)) {
        BitWord right = BIT_masks[last & 63];
        *word |= ~(BIT_masks[startBit] - 1) & (right | (right - 1));
    } else {
        *word++ |= ~(BIT_masks[startBit] - 1);
        count -= 64 - startBit;
        unsigned bytes = (count >> 6) * sizeof(BitWord);
        memset(word, 0xff, bytes);
        word += count >> 6;
        if (count & 63) {
            BitWord right = BIT_masks[last & 63];
            *word |= right | (right - 1);
        }
    }
}

// @ 0x100c8ef0 open 90% regalloc: the original keeps the range in edi and its start in ecx. The build uses esi for the range and saves edi after the null check.
void NColGetPhysregAvail(tagBV *avail, tagSYM *reg, unsigned first, unsigned last)
{
    FbvZeroAll(avail);
    tagNCOLTUPRGN *r = NColFindFirstOverlappingAvailRegion(reg, first, last);
    if (!r)
        return;
    do {
        if (r->start > last)
            break;
        if (r->end >= first) {
            unsigned lo = first > r->start ? first : r->start;
            unsigned hi = last < r->end ? last : r->end;
            setRange(avail, lo - first, hi - first);
        }
        r = Read_next(r);
    } while (r);
}
