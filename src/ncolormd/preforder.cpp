// build: /O2
// The order in which the general registers are tried for one symbol.
#include "tuple.h"

// One 64-bit piece of a sparse bit vector; the pieces stand in order of firstBit.
#pragma pack(push, 4)
struct SbvChunk {
    unsigned long firstBit;                         // 0x0
    unsigned __int64 bits;                          // 0x4
    SbvChunk *next;                                 // 0xc
};
#pragma pack(pop)

struct tagBV {
    SbvChunk *chunks;                               // 0x0
};

struct tagSYM {
    TupleType type;                                 // 0x0
    char field_4[0x40];
    tagBV *antiPreferred;                           // 0x44: the registers to try last
};

// One register of the function's register table.
struct RegTableEntry {
    char field_0[9];
    unsigned char used;                             // 0x9: 0x10 once the function uses the register
    char field_a[0x64 - 0xa];
};

extern const unsigned __int64 BIT_masks[];
extern const unsigned long RegAttrib[];             // bit 0: the callee has to save the register
extern __declspec(thread) RegTableEntry *tls_113f4;
extern __declspec(thread) unsigned long *tls_119c4; // room for 15 registers and the 0 that ends the list

// rax, rcx, rdx, rbx, rdi, rsi, rbp
extern const unsigned long g_10002704[7];
// r8, r9, r10, r11, r14, r15, r12, r13
extern const unsigned long g_1000553c[8];

static __forceinline SbvChunk *FindChunk(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63;
    for (SbvChunk *chunk = bv->chunks; chunk; chunk = chunk->next) {
        if (chunk->firstBit < first)
            continue;
        if (chunk->firstBit == first)
            return chunk;
        break;
    }
    return 0;
}

static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    SbvChunk *chunk = FindChunk(bv, bit);
    return chunk && (chunk->bits & BIT_masks[bit & 63]) != 0;
}

// @ 0x1009e500 open 80% regalloc: two return paths recovered, sparse chunk spills and the fourth loop's order reload still differ
unsigned long *NColMdGetPrefRegOrder(tagSYM *sym)
{
    unsigned long *order = tls_119c4;
    unsigned long subreg;
    unsigned size = (unsigned short)sym->type.bits & 0xfff;
    // The original's profile tests the commonest size in front of the jump table, which still has an entry for it.
    if (size == 8) {
        subreg = 0;
    } else {
        switch (size) {
        case 1: subreg = 0x30; break;
        case 2: subreg = 0x20; break;
        case 4: subreg = 0x10; break;
        case 8: subreg = 0; break;
        default: __assume(0);
        }
    }

    unsigned n = 0;
    for (int i = 0; i < 7; ++i) {
        unsigned long reg = g_10002704[i];
        if (sym->antiPreferred && TestBit(sym->antiPreferred, reg))
            continue;
        if (!(RegAttrib[reg] & 1) || (tls_113f4[reg].used & 0x10))
            order[n++] = subreg + reg;
    }
    for (int i = 0; i < 8; ++i) {
        unsigned long reg = g_1000553c[i];
        if (sym->antiPreferred && TestBit(sym->antiPreferred, reg))
            continue;
        if (!(RegAttrib[reg] & 1))
            order[n++] = subreg + reg;
    }
    for (int i = 0; i < 7; ++i) {
        unsigned long reg = g_10002704[i];
        if (sym->antiPreferred && TestBit(sym->antiPreferred, reg))
            continue;
        if ((RegAttrib[reg] & 1) && !(tls_113f4[reg].used & 0x10))
            order[n++] = subreg + reg;
    }
    for (int i = 0; i < 8; ++i) {
        unsigned long reg = g_1000553c[i];
        if (sym->antiPreferred && TestBit(sym->antiPreferred, reg))
            continue;
        if (RegAttrib[reg] & 1)
            order[n++] = subreg + reg;
    }
    // The no-exclusions path terminates its own list before the two fallback walks.
    if (!sym->antiPreferred) {
        order[15] = 0;
        return order;
    }
    for (int i = 0; i < 7; ++i) {
        unsigned long reg = g_10002704[i];
        if (!sym->antiPreferred || TestBit(sym->antiPreferred, reg))
            order[n++] = subreg + reg;
    }
    for (int i = 0; i < 8; ++i) {
        unsigned long reg = g_1000553c[i];
        if (!sym->antiPreferred || TestBit(sym->antiPreferred, reg))
            order[n++] = subreg + reg;
    }
    order[15] = 0;
    return order;
}
