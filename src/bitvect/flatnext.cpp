// Continue a flat scan in TLS. An empty word advances the cursor, but
// the last word can also contain bits beyond the vector's logical end.
#include "storage.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

extern const BitWord BIT_clear_masks[];
unsigned long BvGetNextSetPos(BitWord);

struct FlatScan {
    tagBV *vector;
    BitWord remaining;
    BitWord *word;
    unsigned index;
    unsigned long bit;

    __forceinline void load(BitWord *current)
    {
        word = current;
        remaining = *word;
    }
};
struct FlatState {
    char pad_0[0xb998];
    FlatScan scan;
};
extern __declspec(thread) FlatState tls_0;

// @ 0x10053d40 open 90% regalloc: the TLS word pointer stays live across the load and the mask index uses ecx
unsigned long FbvNext(tagBV *bv)
{
    if (bv) {
        tls_0.scan.vector = bv;
        tls_0.scan.word = bv->words;
        tls_0.scan.index = 0;
        tls_0.scan.remaining = *bv->words;
    }
    while (!tls_0.scan.remaining) {
        ++tls_0.scan.index;
        if (tls_0.scan.index * 64 >= tls_0.scan.vector->bitCount)
            return ~0UL;
        ++tls_0.scan.word;
        _ReadWriteBarrier();
        tls_0.scan.load(tls_0.scan.word);
    }
    tls_0.scan.bit = BvGetNextSetPos(tls_0.scan.remaining);
    if (tls_0.scan.bit == ~0UL)
        return ~0UL;
    _ReadWriteBarrier();
    tls_0.scan.bit += tls_0.scan.index * 64;
    _ReadWriteBarrier();
    if (tls_0.scan.bit >= tls_0.scan.vector->bitCount)
        return ~0UL;
    _ReadWriteBarrier();
    tls_0.scan.remaining &= BIT_clear_masks[tls_0.scan.bit & 63];
    return tls_0.scan.bit;
}
