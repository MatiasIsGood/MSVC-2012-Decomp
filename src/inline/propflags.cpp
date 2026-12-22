// Propagating function flags from one function record to another.
#include "fleet/tuple_s012.h"
#include "accessors.h"

CHECKED_READ(flags_e4)

struct tagFUNCINNER {
    char pad_0[0x20];
    int field_20;
};

struct tagFUNC {
    tagFUNCINNER *inner;
    char pad_4[0x64];
    int field_68;
    char pad_6c[0x78];
    int flags_e4;
    int flags_e8;
};

extern void __fastcall FPMPropagateFlags(tagFUNC *f);

// @ 0x100ba640 open 97% layout: the profiled cold blocks reorder the flag propagation tail and the frame differs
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
    FPMPropagateFlags(dst);
    dst->flags_e8 |= src->flags_e8 & 0x10;
    dst->flags_e8 |= src->flags_e8 & 0x20;
    dst->flags_e8 |= src->flags_e8 & 8;
    dst->flags_e4 |= Read_flags_e4(src) & 8;
    if (!dst->field_68)
        dst->field_68 = src->field_68;
    else
        dst->flags_e4 &= ~0x20;
    if (Read_flags_e4(src) & 2) {
        if ((dst->inner->field_20 & 0x10000000) && !(src->inner->field_20 & 0x10000000))
            dst->inner->field_20 &= ~0x10000000;
    } else {
        dst->flags_e4 |= Read_flags_e4(src) & 2;
    }
    if (Read_flags_e4(src) & 0x20) {
        dst->flags_e8 |= src->flags_e8 & 0x2000000;
        dst->flags_e8 |= src->flags_e8 & 0x8000;
    }
}
