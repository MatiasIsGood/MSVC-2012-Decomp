// Global data-flow: kill the expressions that are kept for the pas index of a symbol.
#include "symtab.h"

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                          // +4, the front end's symbol
    char pad_8[4];
    tagSYM *base;                               // +0xc
};

struct tagBV;
void SbvOr(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);

extern __declspec(thread) FESYMMAP tls_858;
extern __declspec(thread) tagBV **tls_e294;     // by pas index
// The sets of the block at hand (available.cpp).
struct AvailSets {
    tagBV *gen;
    tagBV *kill;
    tagBV *field_8;
};
extern __declspec(thread) AvailSets tls_dd64;

// The body of SSGetPASIndex (src/p2symtab-accessors/attributes.cpp), inlined here: 0 for a symbol without an entry.
static __forceinline unsigned PasIndexOf(tagSYMBOL *sym)
{
    FESYMMAP::MapEntry *entry = tls_858.buckets[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->pasIndex : 0;
}

// @ 0x1018f8a0 forced 0,1,3,4,6,2/5; frame align pad
void GdfKillAliasesSym(tagSYM *sym)
{
    tagBV *bv = tls_e294[PasIndexOf(sym->base->symbol)];
    SbvOr(tls_dd64.field_8, bv);
    SbvOr(tls_dd64.kill, bv);
    SbvMinus(tls_dd64.gen, bv);
}
