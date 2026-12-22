// Recognise a leaf that sign-extends the low 32 bits of its value.
// build: /Oy
#include "fleet/tuple_s012.h"
#include "accessors.h"

CHECKED_READ(field_2c)

struct Sym {
    char filler[0x24];
    char filler2[0x16];             // 0x24..0x39
    unsigned char field_3a;         // 0x3a
};

extern void __stdcall Init(int, int, void *);
extern __int64 __stdcall FixIval(int, int);

// @ 0x101429f0 open 93% regalloc: the original allocates the by-address temporary inside the kind-7 branch
int __fastcall SzoLeafHiSignExtensionOfLo32(Tuple *t)
{
    unsigned char kind = t->kind;
    if (!kind)
        return 0;
    if (kind <= 2) {
        Sym *sym = (Sym *)t->field_24;
        return (sym->field_3a >> 2) & 1;
    }
    if (kind != 7)
        return 0;
    int v = t->field_28;
    unsigned short bits = (unsigned short)t->type.bits & 0xfff;
    int slot;
    Init(1, bits, &slot);
    __int64 fixed = FixIval(v, Read_field_2c(t));
    return (__int64)v == fixed;
}
