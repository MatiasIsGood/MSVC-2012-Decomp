// Kills a symbol's definition in the global data-flow graph (globdf.obj).
#include "gdf.h"

struct tagDFNODE {
    char field_0[0xc];
    int *field_c;           // 0xc
    char field_10[0x10];
    unsigned field_20;      // 0x20
    unsigned field_24;      // 0x24
    unsigned field_28;      // 0x28
    tagDFNODE *next;        // 0x2c
};

struct tagSYM {
    char field_0[0xc];
    tagDFNODE *field_c;     // 0xc
    char field_10[0x10];
    unsigned field_20;      // 0x20
    unsigned field_24;      // 0x24
    unsigned field_28;      // 0x28
};

extern __declspec(thread) char tls_dd58;

// @ 0x10179400 open 7% partial: symbol/node interval-overlap skeleton only; the kill lists and TLS state walks are not reconstructed
void __fastcall GdfKillSym(tagSYM *sym)
{
    tagDFNODE *node = sym->field_c;
    if (node->field_c[1] != 0)
        return;
    for (; node; node = node->next) {
        if (sym->field_28 <= node->field_28 &&
            sym->field_24 + sym->field_28 >= node->field_24 + node->field_28) {
            if (*(int *)(tls_dd58) == 0)
                break;
        }
    }
}

