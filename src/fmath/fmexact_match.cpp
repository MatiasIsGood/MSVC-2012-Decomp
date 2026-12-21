// build: ltcg /Oi
// Exact 8-byte float comparison (fmath.obj): storing memcmp's tri-state result under /O1 /Oi keeps the call and test/sete cl.
#include "real.h"
#include <string.h>

extern "C" {
// @ 0x1018f4b0 exact
int __cdecl _FMexact_match(const s_realt *a, const s_realt *b)
{
    int r = memcmp(&a->value, &b->value, sizeof(double));
    return r == 0;
}
}
