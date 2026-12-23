// build: ltcg
// @ 0x10067b40 open 90% layout: profile-arranged blocks; our loops are rotated (bottom test) where the original tests at the top, TLS base reloaded instead of kept in ebx/edi, frame 0xc vs 8 (align pad adds nothing) 90%
// BpStoreHeuristic from bp.obj: the successor holding a store of a register to memory (and
// not post-dominating) is unlikely. 2005 reference bp.c. TLS is reached the way the original
// does: fs:[0x2c] -> tls_index slot -> block base (see src/globopt/symavail.cpp).
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                              // 0x1c
    Tuple *last;                               // 0x20
    char field_24[0x94];
    unsigned long number;                      // 0xb8
};

extern int tls_index;                          // the module's TLS slot index
extern "C" unsigned long __readfsdword(unsigned long offset);
int __fastcall MscIsTupCopy(Tuple *t, int);
unsigned char FbvTestBit(tagBV *, unsigned long);

static __forceinline tagBV **tls_b9c0()
{
    return *(tagBV ***)((char *)((void **)__readfsdword(0x2c))[tls_index] + 0xb9c0);
}

// Kept here so LTCG can see that the second parameter is never read (the original's
// call passes no argument for it).
__declspec(noinline) int __fastcall MscIsTupCopy(Tuple *t, int)
{
    unsigned long op = t->opcode;
    return op == 1 || op == 0x125 || op == 0x268 || op == 0x189 || op == 0x269;
}

int __fastcall BpStoreHeuristic(tagBLOCK *b, tagBLOCK *s1, tagBLOCK *s2)
{
    int st2 = 0, st1 = 0;
    for (Tuple *t = s2->first->next; t != s2->last; t = t->next) {
        if (MscIsTupCopy(t, 0) && t->src->kind == 1 &&
            (t->dst->kind == 2 || t->dst->kind == 6)) {
            st1 = 1;
            break;
        }
    }
    for (Tuple *t = s1->first->next; t != s1->last; t = t->next) {
        if (MscIsTupCopy(t, 0) && t->src->kind == 1 &&
            (t->dst->kind == 2 || t->dst->kind == 6)) {
            st2 = 1;
            break;
        }
    }
    if (st2 != st1) {
        tagBV **bv = tls_b9c0();
        if (st2 && !FbvTestBit(bv[b->number], s1->number))
            return 0;
        if (st1 && !FbvTestBit(bv[b->number], s2->number))
            return 1;
    }
    return -1;
}
