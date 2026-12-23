// build: ltcg
// Killing the values reaching a call.
#include "tuple.h"
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_clear_masks[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;                             // 0x00
    BitWord bits;                                       // 0x04
    tagSBV *next;                                       // 0x0c
};

struct tagSBVNEXTPOS {
    tagSBV *node;                                       // 0x00
    BitWord bits;                                       // 0x04, the bits of the node not visited yet
};
#pragma pack(pop)

enum SSACLASS { SSACLASS_2 = 2 };

struct tagOPTRENAME {
    int state;                                          // 0x00, 3: killed
    int field_4[4];                                     // 0x04
    struct tagKillAct *killActions;                            // 0x14
};

struct tagKillAct {
    tagOPTRENAME *target;                               // 0x00
    tagKillAct *next;                                   // 0x04
};

extern __declspec(thread) tagBV *tls_11478;             // the numbers that a call kills
extern __declspec(thread) tagOPTRENAME **tls_11460;     // the top of the rename stacks, by number

unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void SsaOptKillWithRegSet(Tuple *regSet, Tuple *call, tagBLOCK *block);

// Its own code is in peepholes.cpp; here it tells the link which registers a call of it leaves alone.
__declspec(noinline) void SsaOptKillWith(tagKillAct *actions)
{
    while (actions) {
        tagOPTRENAME *top = actions->target;
        if (!top || top->state == 3)
            return;
        top->state = 3;
        if (top->killActions)
            SsaOptKillWith(top->killActions);
        actions = actions->next;
    }
}

static __forceinline unsigned long GetNextSetPos(BitWord bits)
{
    unsigned long word = (unsigned long)bits;
    unsigned long base;
    if (word) {
        base = 0;
    } else {
        word = (unsigned long)(bits >> 32);
        base = 32;
    }
    unsigned long pos;
    if (_BitScanForward(&pos, word))
        return pos + base;
    return ~0UL;
}

static __forceinline unsigned long NextBit(tagSBV *&node, BitWord &bits)
{
    if (!bits) {
        if (!node)
            return ~0UL;
        node = node->next;
        if (!node)
            return ~0UL;
        bits = node->bits;
    }
    unsigned long bit = GetNextSetPos(bits);
    if (bit != ~0UL) {
        bit += node->firstBit;
        bits &= BIT_clear_masks[bit & 63];
    }
    return bit;
}

// @ 0x10188670 open 85% layout: the original does not thread the two `return -1` of NextBit to the exit, and reads tls_11460 again in every round
void SsaOptKillWithCall(Tuple *call, tagBLOCK *block, SSACLASS cls)
{
    if (cls == SSACLASS_2) {
        for (Tuple *dst = call->dst; dst; dst = dst->next) {
            if (dst->kind == 0xa)
                SsaOptKillWithRegSet(dst, call, block);
        }
    }
    tagSBVNEXTPOS pos;
    unsigned long i = SbvNextEx(tls_11478, &pos);
    if (i == ~0UL)
        return;
    tagSBV *node = pos.node;
    BitWord bits = pos.bits;
    for (; i != ~0UL; i = NextBit(node, bits)) {
        tagOPTRENAME *top = tls_11460[i];
        if (top && top->state != 3) {
            top->state = 3;
            if (top->killActions)
                SsaOptKillWith(top->killActions);
        }
    }
}
