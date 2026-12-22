// A pre-pass over the symbols of a function before lowering.
#include "fleet/lowerw_s007.h"
#include "accessors.h"

CHECKED_READ(line_20)

extern "C" void __fastcall WvmLoRemoveSymSets(void *);
extern "C" int tls_index;
extern "C" __declspec(thread) unsigned short tls_dcbc;
extern "C" __declspec(thread) unsigned char *tls_dcb0;

struct LoSymbol {
    char field_0[4];
    LoSymbol *next_4;
    int opcode_8;
    unsigned char kind_c;
    char field_d[0x13];
    unsigned short line_20;
};

struct LoModule {
    void *field_0;
    LoSymbol *first_4;
};

// @ 0x101a5390 open 85% layout: the kind dispatch has several cold blocks whose order follows the profile,
// and the direct TLS reads differ from __declspec(thread) access.
void __fastcall WvmLoPreprocess(tagFUNC *func)
{
    LoModule *mod = *(LoModule **)((char *)func + 8);
    LoSymbol *end = *(LoSymbol **)((char *)*(void **)((char *)mod + 4) + 0x20);
    LoSymbol *sym = *(LoSymbol **)((char *)*(void **)((char *)*(void **)mod + 0x1c) + 4);
    while (sym != end) {
        tls_dcbc = Read_line_20(sym);
        if (Read_line_20(sym)) {
            unsigned char *base = *(unsigned char **)((char *)func + 0x48);
            tls_dcb0 = base + Read_line_20(sym);
        }
        unsigned char kind = sym->kind_c;
        if (kind <= 0x10) {
            WvmLoRemoveSymSets(sym);
        } else if (kind == 0x11 || kind == 0x14) {
            if (kind == 0x14 && sym->opcode_8 == 0x54d)
                WvmLoRemoveSymSets(sym);
        }
        sym = sym->next_4;
    }
}
