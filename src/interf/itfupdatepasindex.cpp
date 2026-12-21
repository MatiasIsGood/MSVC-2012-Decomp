// interf.obj: update the PAS index recorded on a tuple.
// build: /Oy
#include "internal.h"

extern int tls_index;                                          // this module's TLS slot (plain global)
extern "C" unsigned long __readfsdword(unsigned long offset);

struct PasWord { unsigned lo, hi; };                           // map table entry, walked as two words per entry

// The thread's TLS block: tls_ec1c (the map table) at offset 0xec1c, tls_ec48 (first PAS index) at 0xec48.
struct TlsBlock {
    char pad_ec1c[0xec1c];
    PasWord *pasMap;                                           // 0xec1c: tls_ec1c, the PAS map table
    char pad_to_ec48[0xec48 - 0xec1c - sizeof(PasWord *)];
    unsigned firstPasIndex;                                    // 0xec48: tls_ec48
};

__forceinline TlsBlock *getTls()
{
    return ((TlsBlock **)__readfsdword(0x2c))[tls_index];
}

unsigned ItfNewPAS(unsigned pas, long delta, unsigned baseType);

// @ 0x10172440 open 93% regalloc: the compiler keeps the tuple in ebp and orders the callee-saved saves before the TLS load; the original keeps the tuple in ebx, loads fs:[0x2c] first and reads the PAS base straight from the TLS block (esi=TLS block via [eax+esi*4]) with no frame pointer. The remaining gap is register allocation / instruction ordering, not source logic: the TLS model now matches (fs:[0x2c] + plain-global tls_index + single block base at 0xec1c/0xec48).
void __fastcall ItfUpdatePasIndex(Tuple *t, unsigned pas)
{
    TlsBlock *tls = getTls();
    if (pas >= tls->firstPasIndex) {
        unsigned short kind = (unsigned short)t->type.bits & 0xfff;
        unsigned slot = (unsigned)t->field_28 - tls->firstPasIndex;
        slot += slot;
        unsigned delta = tls->pasMap[slot + 1].hi;
        unsigned other = (pas - tls->firstPasIndex) * 2;
        delta -= tls->pasMap[other + 1].hi;
        t->field_28 = (int)ItfNewPAS(pas, delta, kind);
    }
}
