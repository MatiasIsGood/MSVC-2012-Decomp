// Finding the canonical induction variable of a loop.
#include "tuple.h"

struct tagLOOP;
struct tagSYM;
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);

// A symbol holds one of these records describing the induction variable it stands for.
struct CanonIVHolder {
    char field_0[4];
    int kind;
    char field_8[4];
    Tuple *candidate;
};
struct CanonSym {
    char field_0[0x1c];
    CanonIVHolder *canon;
};

// @ 0x101a69a0 forced 0,2,4,5,6,7,8,1,3; reg _h2$1 edx
int __fastcall LoptGetCanonIV(tagLOOP *loop, tagSYM *sym, Tuple **p1, Tuple **p2, Tuple **p3)
{
    CanonIVHolder *h = ((CanonSym *)sym)->canon;
    if (h->kind == 0x539 || h->kind == 0x53a) {
        Tuple *iv = h->candidate;
        if (!LoptIsInductionVariable(iv))
            return 0;
        *p3 = iv->next;
        CanonIVHolder *h2 = ((CanonSym *)iv->sym)->canon;
        if (!h2)
            return 0;
        Tuple *inner = h2->candidate;
        if (((CanonSym *)inner->sym)->canon)
            return 0;
        if (h2->kind != 0x53b)
            return 0;
        *p1 = inner;
        *p2 = inner->next;
        return 1;
    }
    return 0;
}
