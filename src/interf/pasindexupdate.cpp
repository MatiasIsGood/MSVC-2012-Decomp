// interf.obj: update the PAS index recorded on a tuple.
// build: /Oy
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ec48;            // first PAS index held in the map table
struct PasWord { unsigned lo, hi; };                    // map table is walked two words to an entry
extern __declspec(thread) PasWord *tls_ec1c;

unsigned ItfNewPAS(unsigned pas, long delta, unsigned baseType);

// superseded by src/interf/itfupdatepasindex.cpp (writes its own marker for 0x10172440)
void __fastcall ItfUpdatePasIndex(Tuple *t, unsigned pas)
{
    if (pas >= tls_ec48) {
        unsigned short kind = (unsigned short)t->type.bits & 0xfff;
        unsigned slot = (unsigned)t->field_28 - tls_ec48;
        slot += slot;
        unsigned delta = tls_ec1c[slot + 1].hi;
        unsigned other = (pas - tls_ec48) * 2;
        delta -= tls_ec1c[other + 1].hi;
        t->field_28 = (int)ItfNewPAS(pas, delta, kind);
    }
}
