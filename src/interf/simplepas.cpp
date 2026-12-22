// interf.obj: the simple PAS number of a symbol, following the maps kept for it.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ec48;
struct PasWord { unsigned lo, hi; };
struct tagPAS { tagPAS *next; tagSYM *sym; };
extern __declspec(thread) PasWord *tls_ec1c;
extern __declspec(thread) tagBV **tls_ebf4;
extern __declspec(thread) tagPAS **tls_ebf0;

int __fastcall ItfIsAggregatePasIndex(unsigned pas);
unsigned long FbvCount(tagBV *bv);

// @ 0x10179f00 forced 0,1,2,3,4,5,6,8,9,7
tagSYM *__fastcall ItfSimplePasIndex(unsigned pas)
{
    // The remap path reads the PAS limit again for the subtraction.
    if (pas >= *(volatile unsigned *)&tls_ec48)
        pas = tls_ec1c[(pas - tls_ec48) * 2].lo;
    if (ItfIsAggregatePasIndex(pas))
        return 0;
    tagBV *bv = tls_ebf4[pas];
    if (!bv)
        return 0;
    tagPAS *entry = tls_ebf0[pas];
    if (!entry || entry->next)
        return 0;
    tagSYM *leaf = entry->sym;
    if (leaf->byte_8 != 0xc)
        return FbvCount(bv) == 1 ? leaf : 0;
    return 0;
}
