// build: ltcg /O2 /Oi-
#include "real.h"
#include <string.h>

extern "C" {
// @ 0x1018f4b0 open 80% other: memcmp matches but the compiler tests its result with neg/sbb/inc rather than test/sete
int __cdecl _FMexact_match(const s_realt *a, const s_realt *b)
{
    bool equal = false;
    if (memcmp(&a->value, &b->value, sizeof(double)) == 0)
        equal = true;
    return equal;
}

// @ 0x100f7160 exact
int __cdecl _FMr4_rt(const float *src, s_realt *out)
{
    out->value = *src;
    out->precision = 4;
    return 0;
}

// @ 0x100f7180 exact
int __cdecl _FMr8_rt(const double *src, s_realt *out)
{
    out->value = *src;
    out->precision = 8;
    return 0;
}

// @ 0x100f7170 exact
int __cdecl _FMrt_r8(const s_realt *src, double *out)
{
    *out = src->value;
    return 0;
}
}
