// Functions of batch 104: coff.obj, sehgenw.obj and dbg.obj.
#include "tuple.h"

// The fields of tagSYMBOL these functions touch.
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_00[0xc];
    tagSYMBOL *field_c;         // 0x0c
    char pad_10[8];
    unsigned long value;        // 0x18: offset of the symbol inside its section
    char pad_1c[4];
    unsigned long flags;        // 0x20
    char pad_24[0x11];
    unsigned char field_35;     // 0x35
    char pad_36[0x11];
    unsigned char field_47;     // 0x47
    char pad_48[3];
    unsigned char storageClass; // 0x4b
};
#pragma pack(pop)

// The thread's compiler state, reached through the TLS variable at block offset 8.
struct TlsState {
    char field_0[0x848];
    void *module;               // 0x848 of the variable, 0x850 of the block
};
extern __declspec(thread) TlsState tls_8;

extern "C" unsigned long WvmFuncPtrRelocsKey;

void __fastcall coff_setsection(tagSYMBOL *);
void __fastcall coff_fixup(unsigned long, tagSYMBOL *, unsigned short);
void __cdecl CoffWriteLong(unsigned long);
void __fastcall IfilePutNbytes(const char *, unsigned, int);
tagSYMBOL *__fastcall symlook(unsigned long, void *);
tagSYMBOL *__fastcall new_assocseg(tagSYMBOL *, tagSYMBOL *, int);

// Writes the COFF relocation entry of a function-pointer token: the offset,
// the token as the symbol index and the relocation type, then grows the
// segment by the entry's size. The original looks the module up on both
// paths, so the two loads are kept apart here with volatile reads.