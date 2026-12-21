// Building the per-index PAS lists from the auxiliary symbol sets.
#include "internal.h"

// Sparse bit-vector words are packed on 4-byte boundaries on x86.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV { tagSBV *head; };
extern const unsigned __int64 BIT_masks[];
char *__fastcall getmem(unsigned pool, unsigned bytes);

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ec48;
extern __declspec(thread) unsigned tls_ebc4;
extern __declspec(thread) unsigned tls_ebd0;
extern __declspec(thread) char *tls_ebc8;
extern __declspec(thread) tagBV *tls_ebf8;
extern __declspec(thread) tagBV **tls_ebf4;

void __fastcall BuildPASListForIndex(unsigned index, unsigned next);

static __forceinline tagSBV *FindPasWord(tagBV *bv, unsigned index)
{
    unsigned base = index & ~63u;
    tagSBV *node = bv->head;
    while (node) {
        if (node->firstBit >= base)
            return node->firstBit == base ? node : 0;
        node = node->next;
    }
    return 0;
}

static __forceinline bool HasPasBit(tagBV *bv, unsigned index)
{
    tagSBV *node = FindPasWord(bv, index);
    return node && (node->bits & BIT_masks[index & 63]) != 0;
}

// @ 0x10052670 open 81% regalloc: sparse word search keeps the node in eax instead of edx and selects the matching word with a mask
void __fastcall BuildPASLists()
{
    unsigned numPAS = tls_ec48;
    unsigned count = tls_ebc4;
    tls_ebd0 = count + 1 + (count >> 2);
    tls_ebc8 = getmem(0, tls_ebd0 * 4);
    for (unsigned i = 1; i <= count; ++i) {
        if (HasPasBit(tls_ebf8, i) && (i >= numPAS || tls_ebf4[i]))
            BuildPASListForIndex(i, i + 1);
    }
}
