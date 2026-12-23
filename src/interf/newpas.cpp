// interf.obj: allocate a PAS index covering a range of values.
#include "internal.h"

extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_ebc0;
extern __declspec(thread) unsigned tls_ec48;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
struct PasWord { unsigned lo, hi; };
extern __declspec(thread) PasWord *tls_ec1c;

unsigned ItfNewPASAux(unsigned counter, long a, unsigned b, unsigned c, unsigned d, unsigned e);

// @ 0x101724a0 forced 0,1,2,3,4,6,5; conv ?ItfNewPASAux@@YIIIJIIII@Z dead=4; reg t216 edx; reg t217 eax; reg t213 eax; reg _slot$1 edi; reg _delta$1 ebx; reg t218 esi; reg _pas$1 edi
unsigned __fastcall ItfNewPAS(unsigned pas, long delta, unsigned extra)
{
    if (tls_dcf4 && !FWvmSafe.value && tls_ebc0 && pas >= tls_ec48) {
        pas -= tls_ec48;
        unsigned slot = pas * 2;
        delta += tls_ec1c[slot + 1].hi;
        return ItfNewPASAux(tls_ec1c[slot].hi, delta,
                            extra, tls_ec1c[slot].lo, pas, 0);
    }
    return pas;
}
