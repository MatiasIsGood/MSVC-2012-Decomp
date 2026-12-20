// Symbol-table walk callback used when splitting the symbol table for outlining.
#include "fleet/tuple_s062.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    unsigned char field_8;
    char pad_9[3];
    tagSYMBOL *field_c;
    char pad_10[0x29];
    unsigned char field_39;
    unsigned char field_3a;
    unsigned char field_3b;
    unsigned char field_3c;
    unsigned char field_3d;
    char pad_3e[2];
    unsigned char field_40;
    char pad_41[3];
    unsigned char field_44;
    char pad_45[3];
    unsigned char field_48;
    char pad_49[3];
    unsigned char field_4c;
};
#pragma pack(pop)

struct tagOTHER {
    char field_0[0xc];
    unsigned char field_c;
};

struct tagSYMWALKDATA {
    tagSYMBOL **syms;
    tagOTHER *other;
};

// @ 0x101e02d0 exact
void __fastcall OtlSplitSymtabCallbackOld(tagSYMWALKDATA *d)
{
    tagSYMBOL *sym = *d->syms;
    if (sym->field_8 == 1)
        return;
    tagSYMBOL *s2 = sym->field_c;
    s2->field_39 = 1;
    tagOTHER *o = d->other;
    if (!o)
        return;
    if (o->field_c != 3)
        return;
    // Two adjacent byte stores combine into the original's mov word [s2+0x3b], 0x101.
    s2->field_3b = 1;
    s2->field_3c = 1;
}
