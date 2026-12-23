// Propagating function flags from one function record to another.
// build: ltcg
#include "fleet/tuple_s012.h"
#include "accessors.h"

CHECKED_READ(flags_e4)

struct tagFUNCINNER {
    char pad_0[0x20];
    int field_20;
};

struct tagFUNC {
    tagFUNCINNER *inner;
    char pad_4[0x1c];
    unsigned fpmodel;               // 0x20
    char pad_24[0x44];
    int field_68;
    char pad_6c[0x78];
    int flags_e4;
    int flags_e8;
};

// The same body as src/fpmodel/propagateflags.cpp, which has the marker. The link sees here that it leaves edx alone, so
// PropagateFlags keeps `src` there across the call.
__declspec(noinline) void __fastcall FPMPropagateFlags(tagFUNC *to, tagFUNC *from)
{
    if (!(from->flags_e4 & 0x80))
        return;
    to->fpmodel |= from->fpmodel & 0x1000;
    to->fpmodel |= from->fpmodel & 0x10000;
    to->fpmodel |= from->fpmodel & 4;
    to->fpmodel |= from->fpmodel & 0x80;
    to->flags_e4 |= 0x80;
}

// @ 0x100ba640 forced 0,1,2,7,9,8,3,6/4,5
void __fastcall PropagateFlags(tagFUNC *dst, tagFUNC *src)
{
    dst->flags_e4 |= Read_flags_e4(src) & 0x40;
    dst->flags_e4 |= Read_flags_e4(src) & 0x80;
    dst->flags_e4 |= Read_flags_e4(src) & 0x100;
    dst->flags_e4 |= Read_flags_e4(src) & 0x800;
    dst->flags_e4 |= Read_flags_e4(src) & 0x1000;
    dst->flags_e4 |= Read_flags_e4(src) & 0x200000;
    dst->flags_e4 |= Read_flags_e4(src) & 0x1000000;
    dst->flags_e4 |= Read_flags_e4(src) & 0x8000;
    dst->flags_e8 |= src->flags_e8 & 0x20000;
    FPMPropagateFlags(dst, src);
    dst->flags_e8 |= src->flags_e8 & 0x10;
    dst->flags_e8 |= src->flags_e8 & 0x20;
    dst->flags_e8 |= src->flags_e8 & 8;
    dst->flags_e4 |= Read_flags_e4(src) & 8;
    if (!dst->field_68)
        dst->field_68 = src->field_68;
    if (Read_flags_e4(src) & 2) {
        if ((dst->inner->field_20 & 0x10000000) && !(src->inner->field_20 & 0x10000000))
            dst->inner->field_20 &= ~0x10000000;
    }
    dst->flags_e4 |= Read_flags_e4(src) & 2;
    if (!(Read_flags_e4(src) & 0x20))
        dst->flags_e4 &= ~0x20;
    dst->flags_e8 |= src->flags_e8 & 0x2000000;
    dst->flags_e8 |= src->flags_e8 & 0x8000;
}
