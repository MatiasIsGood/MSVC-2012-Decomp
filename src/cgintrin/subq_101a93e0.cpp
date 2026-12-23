// build: ltcg
// Peephole for an XMM compare whose result feeds a conditional branch.
#include "tuple.h"
#include <intrin.h>

struct tagSYM {
    char pad_00[0x18];
    Tuple *field_18;             // 0x18
};

struct IntrinsicInfo {
    unsigned flags;              // 0x00
    unsigned field_4;            // 0x04
    unsigned field_8;            // 0x08
};
extern const IntrinsicInfo g_102faf5c[];
extern const IntrinsicInfo g_102faf60[];
extern const unsigned char g_10021c76[];
extern const unsigned char TupCCInverse[];
extern int tls_index;

static __forceinline int KindMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

unsigned char CCPTupCondcode(Tuple *);
void __fastcall CCPChangeCC(Tuple *, unsigned char);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
Tuple *__fastcall CgiLowerIntrin(Tuple *);

// @ 0x101a93e0 open 92% layout: 396 of 437 bytes are the profiled-cold body; with shrinkwrap:off the prologue matches, the remaining gap is block order and the global-reference offsets
Tuple *__fastcall CgiXmmCmpPeep(Tuple *t, Tuple **out)
{
    if (!(g_102faf5c[t->intrinNum].flags & 8))
        return 0;
    Tuple *dst = t->dst;
    if (!dst)
        return 0;
    if (!KindMask(dst->kind))
        return 0;
    if (!dst->sym->field_18)
        return 0;
    Tuple *use = Tuple::FindUse(t, 0);
    if (use->opcode != 0x53d)
        return 0;
    Tuple *mem = use->src->next;
    if (mem->kind != 7)
        return 0;
    if (mem->field_28 | mem->field_2c) {
        if (mem->field_28 != 1 || mem->field_2c)
            return 0;
    }
    Tuple *useDst = use->dst;
    if (!useDst)
        return 0;
    if (!KindMask(useDst->kind))
        return 0;
    if (!useDst->sym->field_18)
        return 0;
    Tuple *test = Tuple::FindUse(use, 0);
    unsigned char cc;
    if (test->opcode == 0x546) {
        cc = 1;
    } else if (test->opcode == 0x552) {
        cc = CCPTupCondcode(test);
        if (cc != 1 && cc != 2)
            return 0;
    } else {
        return 0;
    }
    unsigned char newCC = g_10021c76[g_102faf60[t->intrinNum].flags];
    if (cc == 2) {
        if (mem->field_28 == 1 && !mem->field_2c)
            newCC = TupCCInverse[newCC];
    } else {
        if (!(mem->field_28 | mem->field_2c))
            newCC = TupCCInverse[newCC];
    }
    CCPChangeCC(test, newCC);
    Tuple *old = dst;
    Tuple *res = Tuple::ReplaceDst(t, old, useDst);
    char *threadBlock = (char *)((void **)__readfsdword(0x2c))[tls_index];
    tagSYM *flags = (tagSYM *)(*(char **)(threadBlock + 0x113f4) + 0x89e4);
    res->field_28 = (int)flags;
    Tuple *nextSrc = test->src->next;
    if (test->opcode != 0x552)
        nextSrc->field_28 = (int)flags;
    SymSetSyDef(useDst->sym, t);
    Tuple::Remove(use, (int)t);
    if (out)
        *out = t->next;
    return CgiLowerIntrin(t);
}
