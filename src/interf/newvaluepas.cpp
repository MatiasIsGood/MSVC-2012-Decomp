// Making a new value of a PAS.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ec48;            // the pas number the map table starts at
struct PasWord {                                        // the map table is walked in 8-byte words, two to an entry
    unsigned lo;
    unsigned hi;
};
extern __declspec(thread) PasWord *tls_ec1c;            // the map table
extern __declspec(thread) unsigned tls_ec9c;            // counter of the values made

unsigned ItfNewPASAux(unsigned counter, long a, unsigned b, unsigned c, unsigned d, unsigned e);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x10172510 forced reg _pas$2 ecx; reg t222 esi
unsigned ItfNewValuePas(unsigned pas)
{
    unsigned first = tls_ec48;
    unsigned result = pas;
    if (pas >= first) {
        pas -= first;
        ++tls_ec9c;
        _ReadWriteBarrier(); // Increment the counter before reading the map pointer.
        pas += pas;
        result = ItfNewPASAux(tls_ec9c, tls_ec1c[pas + 1].hi, tls_ec1c[pas + 1].lo, tls_ec1c[pas].lo, result,
                            tls_ec1c[pas].hi);
    }
    return result;
}

// @ 0x10050e60 exact
unsigned ItfGetRealIndex(unsigned pas)
{
    unsigned start = tls_ec48;
    if (pas < start)
        return pas;
    unsigned slot = pas - start;
    slot += slot;
    return tls_ec1c[slot].lo;
}
