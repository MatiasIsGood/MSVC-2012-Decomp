// Recognise a leaf that sign-extends the low 8 bits of its value.
#include "fleet/tuple_s012.h"
#include "accessors.h"

CHECKED_READ(field_28)

struct Sym {
    char filler[0x24];
    char filler2[0x16];             // 0x24..0x39
    unsigned char field_3a;         // 0x3a
};

extern void __stdcall Init(int, int, void *);
extern __int64 __stdcall FixIval(int, int);

// @ 0x10142ae0 open 90% regalloc: the original keeps the value in ebx and caches field_2c in the temporary
int __fastcall SzoLeafHiSignExtensionOfLo8(Tuple *t)
{
    unsigned char kind = t->kind;
    if (!kind)
        return 0;
    if (kind <= 2) {
        Sym *sym = (Sym *)t->field_24;
        return sym->field_3a & 1;
    }
    if (kind != 7)
        return 0;
    int v = (signed char)Read_field_28(t);
    unsigned short bits = (unsigned short)t->type.bits & 0xfff;
    int slot;
    Init(1, bits, &slot);
    __int64 fixed = FixIval(Read_field_28(t), t->field_2c);
    return (__int64)v == fixed;
}
