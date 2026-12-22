// Replace every occurrence of a symbol in the PAS equivalence lists.
#include "internal.h"

struct PasIndexEntry {
    PasIndexEntry *next;
    tagSYM *sym;
};

struct PasRecord {
    char field_0[0x34];
    PasRecord *next;
    PasIndexEntry *symbols;
};

extern __declspec(thread) int tls_ebc0;
extern __declspec(thread) PasIndexEntry **tls_ebf0;
extern __declspec(thread) tagBV *tls_ec14;
extern __declspec(thread) PasRecord *tls_ec30;
extern __declspec(thread) PasRecord *tls_ec34;
extern __declspec(thread) PasRecord *tls_ec44;
extern __declspec(thread) unsigned tls_ec48;

unsigned char __fastcall SbvTestAndClrBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

static __forceinline void ReplaceSym(PasIndexEntry *list, tagSYM *oldSym, tagSYM *newSym)
{
    for (; list; list = list->next) {
        if (list->sym == oldSym)
            list->sym = newSym;
    }
}

// @ 0x10180440 forced 0,28,1,2,6,7,8,12,9,11,3,5,13,17,14,16,18,24,25,26,27,19,23,20,22,4,10,15,21; shrinkwrap off
void __fastcall ItfChangePasSymEquivBase(tagSYM *oldSym, tagSYM *newSym)
{
    if (!tls_ebc0)
        return;
    for (unsigned i = 1; i < tls_ec48; ++i)
        ReplaceSym(tls_ebf0[i], oldSym, newSym);
    ReplaceSym(tls_ec30->symbols, oldSym, newSym);
    ReplaceSym(tls_ec34->symbols, oldSym, newSym);
    for (PasRecord *record = tls_ec44; record; record = record->next)
        ReplaceSym(record->symbols, oldSym, newSym);
    if (SbvTestAndClrBit(tls_ec14, oldSym->field_20))
        SbvSetBit(tls_ec14, (unsigned long)newSym->field_20);
}
