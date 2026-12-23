#include "ssa.h"
#include "accessors.h"

CHECKED_READ(next)
CHECKED_READ(field_b8)

extern __declspec(thread) unsigned char *tls_123e0;
extern __declspec(thread) unsigned *tls_123e4;
extern __declspec(thread) unsigned *tls_11cd0;
extern __declspec(thread) unsigned *tls_123e8;
extern __declspec(thread) unsigned *tls_123ec;
extern __declspec(thread) void *tls_11ccc;
extern __declspec(thread) unsigned tls_114dc;
extern __declspec(thread) unsigned tls_dc50;
extern unsigned *g_10005e18;
extern const unsigned long long BIT_masks[];
extern const unsigned long long g_100013b4[];
extern unsigned g_103fa2d4;

void *__fastcall getmem(unsigned, unsigned);
void *__fastcall FbvCreate(unsigned);
unsigned __fastcall CleanSsaBaseSet(unsigned);
int __fastcall CleanSsaSearchSetForIntConst(unsigned);
__int64 __fastcall FixIval(__int64 v, __int64 *t, int ty);
Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition);

struct Block {
    void *vtable;                   // 0x00
    Block *next;                    // 0x04
    Block *prev;                    // 0x08
    char pad_0c[0xb8 - 0x0c];       // 0x0c
    unsigned field_b8;              // 0xb8
};

struct tagFUNC {
    char pad[8];
    Block **blocks;                 // 0x08
};

// Set up the per-function CleanSSA state: allocate the union-find arrays and
// the bit vector, then record each of the 33 base sets in it.
// @ 0x10126750 open frame: the original builds the bit-vector update through two 64-bit masks and keeps a rotated counter in ebx; the build does not reproduce that register layout
void __fastcall CleanSsaBegin(tagFUNC *func)
{
    (void)func;
    unsigned char *tls = (unsigned char *)tls_123e0;
    *(unsigned *)(tls) = 1;
    unsigned count = tls_114dc;
    unsigned size = count * 4 + 4;
    *(unsigned **)((char *)tls + 0x123e4 - 0x123e0) = (unsigned *)getmem(8, size);
    *(unsigned **)((char *)tls + 0x11cd0 - 0x123e0) = (unsigned *)getmem(8, size);
    *(unsigned **)((char *)tls + 0x123e8 - 0x123e0) = (unsigned *)getmem(8, size);
    *(unsigned **)((char *)tls + 0x123ec - 0x123e0) = (unsigned *)getmem(8, size);
    unsigned long long *words;
    void *bv = FbvCreate(0x160);
    *(void **)((char *)tls + 0x11ccc - 0x123e0) = bv;
    words = (unsigned long long *)*(void **)((char *)tls + 0x11ccc - 0x123e0);

    for (unsigned i = 0; i < 33; ++i) {
        unsigned set = g_10005e18[i];
        unsigned *p = (unsigned *)((char *)tls + 0x12254 - 0x123e0 + i * 4);
        unsigned *q = (unsigned *)((char *)tls + 0x122d8 - 0x123e0 + i * 4);
        unsigned *r = (unsigned *)((char *)tls + 0x1235c - 0x123e0 + i * 4);
        *q = (unsigned)getmem(8, size);
        *r = (unsigned)getmem(8, size);
        *p = i;
        words[set >> 6] |= BIT_masks[set & 63];
        words[set >> 6] |= g_100013b4[set & 63];
    }
}

// Copy the computed set arrays into the per-block tables, then propagate the
// common value over every block, updating the parent table when it changes.
// @ 0x1016a200 open 71% regalloc: the original uses a 33-by-count nested copy loop and a conflict sentinel in edx; the build does not reproduce its register allocation
void __fastcall CleanSsaComputeGlobalInfo(tagFUNC *func)
{
    unsigned char *tls = (unsigned char *)tls_123e0;
    unsigned count = tls_dc50;
    unsigned (*src)[33] = (unsigned (*)[33])((char *)tls + 0x12254 - 0x123e0);
    unsigned (*dst)[33] = (unsigned (*)[33])((char *)tls + 0x1235c - 0x123e0);
    for (unsigned i = 0; i < 33; ++i)
        for (unsigned j = 0; j < count; ++j)
            dst[j][i] = src[j][i];

    int changed = 0;
    unsigned (*base)[33] = (unsigned (*)[33])((char *)tls + 0x122d8 - 0x123e0);
    unsigned (*parent)[33] = (unsigned (*)[33])((char *)tls + 0x123e8 - 0x123e0);
    unsigned *sizes = (unsigned *)((char *)tls + 0x123e8 - 0x123e0 + 33 * 4);
    (void)sizes;
    Block *block = func->blocks ? *func->blocks : 0;
    while (block) {
        for (unsigned i = 0; i < 33; ++i) {
            int value = 0;
            for (Block *b = block; b; b = Read_next(b)) {
                int other = (int)base[i][Read_field_b8(b)];
                if (value == other)
                    continue;
                if (value != 0) {
                    if (other != 0)
                        value = -1;
                } else {
                    value = other;
                }
            }
            if (base[i][0] != (unsigned)value) {
                base[i][0] = (unsigned)value;
                changed = 1;
                if (parent[i][0] == 0)
                    parent[i][0] = (unsigned)value;
            }
        }
        block = Read_next(block);
    }
    (void)changed;
}

// Prove that definition def1 is the same as a leaf reached through the parent
// set of def2, using FixIval to normalise the 64-bit constants.
int __fastcall CleanSsaProveDef1EqLeaf(unsigned def1, unsigned def2, unsigned bits, Tuple *leaf);

// Prove that the two definitions denote the same integer constant.
// @ 0x1013f570 open regalloc: the original halves the two sets and compares their FixIval results in ebx/esi; the build uses a different register plan
int __fastcall CleanSsaProveDef1Eq2(unsigned def1, unsigned def2, unsigned width, unsigned bits)
{
    (void)bits;
    unsigned char *tls = (unsigned char *)tls_123e0;
    unsigned *set = (unsigned *)((char *)tls + 0x123e8 - 0x123e0);
    unsigned a = set[def1];
    unsigned b = set[def2];
    if (!a || !b)
        return 0;
    unsigned sa = CleanSsaBaseSet(a);
    unsigned sb = CleanSsaBaseSet(b);
    if (sa == sb)
        return 0;
    Tuple *ta = (Tuple *)CleanSsaSearchSetForIntConst(sa);
    Tuple *tb = (Tuple *)CleanSsaSearchSetForIntConst(sb);
    if (!ta || !tb)
        return 0;
    int v1 = ta->field_28;
    int v2 = ta->field_2c;
    if (tb->field_28 == v1 && tb->field_2c == v2)
        return 0;
    if (tb->field_28 != v1 || tb->field_2c != v2 || width != 8)
        return 0;
    Tuple **arr = *(Tuple ***) ((char *)tls + 0x11cd0 - 0x123e0);
    if ((arr[def1]->type & 0xfff) < 4 || (arr[def2]->type & 0xfff) < 4)
        return 0;
    if ((ta->type & 0xfff) < 4 || (tb->type & 0xfff) < 4)
        return 0;
    __int64 *t = (__int64 *)&g_103fa2d4;
    __int64 r1 = FixIval(*(__int64 *)&ta->field_28, t, 8);
    if (r1 != *(__int64 *)&ta->field_28)
        return 0;
    __int64 r2 = FixIval(*(__int64 *)&tb->field_28, t, 8);
    return r2 == *(__int64 *)&tb->field_28;
}
