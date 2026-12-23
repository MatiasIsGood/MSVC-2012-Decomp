// build: /GS ltcg
// OptDoubleConstCanMakeSingle from optimize.obj: can the double constant of a tuple be narrowed
// to a single-precision float without loss?
#include "pool.h"
#include <float.h>

extern "C" {
extern int ___security_cookie;
void __cdecl __security_check_cookie(void *);
}

#pragma pack(push, 4)
struct s_realt {
    double value;
    short precision;
};

class Tuple {
public:
    char field_0[0x24];
    s_realt real;                   // 0x24
};
#pragma pack(pop)

int __fastcall _FMrt_r4(const s_realt *, float *);
int __fastcall _FMr4_rt(const float *, s_realt *);
int __fastcall _FMrt_r8(const s_realt *, double *);
int __fastcall _FMr8_rt(const double *, s_realt *);

// @ 0x100f70c0 open 88%
unsigned char __fastcall OptDoubleConstCanMakeSingle(Tuple *t, s_realt *out)
{
    if (t->real.value > -FLT_MAX && t->real.value < FLT_MAX) {
        float single;
        s_realt narrowed;
        double widened;
        s_realt roundtrip;
        s_realt real = t->real;
        _FMrt_r4(&real, &single);
        _FMr4_rt(&single, &narrowed);
        _FMrt_r8(&narrowed, &widened);
        _FMr8_rt(&widened, &roundtrip);
        if (real.value == roundtrip.value) {
            *out = narrowed;
            return 1;
        }
    }
    return 0;
}
