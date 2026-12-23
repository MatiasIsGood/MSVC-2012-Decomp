// Tracking whether a symbol is referenced by a variable's initializer.
#include "globopt.h"
#include "accessors.h"

CHECKED_READ(field_20)

struct tagBV;
extern unsigned char __fastcall SbvTestBit(tagBV *bv, tagBV *bit);
extern void __fastcall SbvSetBit(tagBV *bv, tagBV *bit);
extern unsigned __fastcall MscInterferesWithInitializers(Tuple *t);

extern __declspec(thread) unsigned char tls_0[0xdf00];

// @ 0x1016a340 open 68% layout: the original moves the SbvSetBit call into a cold block; the build keeps it inline
void __fastcall GoptTrackInitializerReferenced(tagFUNC *fn, Tuple *t)
{
    if (((1u << t->kind) & 0x60) != 0)
        return;
    tagSYM *sym = t->sym;
    unsigned char base = sym->field_8;
    if (base != 7 && base != 8)
        return;
    if (*(unsigned *)fn & 0x400000)
        return;
    tagSYM *sym2 = (tagSYM *)sym->field_4;
    if ((Read_field_20(sym2) & 0x4000) != 0)
        return;
    if ((Read_field_20(sym2) & 0x2000) != 0)
        return;
    unsigned char cls = ((unsigned char *)sym2)[0x3b] >> 5 & 0xf;
    if (cls != 1)
        return;
    if ((Read_field_20(sym2) & 0x1000000) != 0)
        return;
    tagBV *bv = *(tagBV **)&tls_0[0xde7c];
    tagBV *bit = (tagBV *)Read_field_20(sym);
    if (!SbvTestBit(bv, bit) && !MscInterferesWithInitializers(t))
        SbvSetBit(bv, bit);
}
