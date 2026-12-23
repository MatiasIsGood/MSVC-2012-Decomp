// Freeing a symbol record from the symbol table.
#include "tuple.h"

struct tagSYMBOL {
    char pad_0[0x28];
    int field_28;              // 0x28
    char pad_2c[0x34 - 0x2c];
    unsigned char field_34;    // 0x34
};
extern int Ltcg;
extern int L2Key;

// @ 0x10117e20 open 2% partial: entry dispatch (kind 4 / kind 1 / Ltcg and L2Key test) only; the free paths are not reconstructed
int __fastcall SsrFree(tagSYMBOL *sym)
{
    unsigned kind = sym->field_34;

    if (kind == 4)
        return 0;
    if (kind == 1)
        return 0;
    if (Ltcg != 0) {
        if (sym->field_28 == L2Key)
            return 0;
    }
    return 0;
}
