// Sets a bit in a dense bit vector and says whether it was set before.
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
enum tagMEMPOOL : int;

// Sparse words start immediately after the 32-bit bit position.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union { BitWord *words; tagSBV *head; };
    int pool : 8;
    unsigned bitCount : 24;
};



static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    return (bv->words[bit >> 6] & BIT_masks[bit & 63]) != 0;
}
static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    bv->words[bit >> 6] |= BIT_masks[bit & 63];
}
// @ 0x1018ac40 forced 0,2,3,1
unsigned char FbvTestAndSetBit(tagBV *bv, unsigned long bit)
{
    int wasSet = TestBit(bv, bit);
    SetBit(bv, bit);
    return wasSet;
}
