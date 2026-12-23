// Functions for batch 85: DbgEmitAllFileNames (dbg.obj), OptPopCvt (optimize.obj) and
// ModResetReplacedSymtab (mod.obj). Each object sees its own layout of the shared
// records, so every function declares what it needs here.
// build: /GS
#include <malloc.h>

// ---------------------------------------------------------------------------
// DbgEmitAllFileNames: register every source file of the module with the debug
// emitter, walking the per-slot lists of the module's file table.
// ---------------------------------------------------------------------------

// An entry of a file list: the wide name, then kind, size and checksum.
struct DbgFileEntry {
    DbgFileEntry *next;                 // 0x00
    int field_4;
    const unsigned short *name;         // 0x08
    unsigned char *info;                // 0x0c: kind, size, checksum...
};

// The module state at TLS 0x850; its file table starts at 0x2c.
struct DbgModule {
    char field_0[0x2c];
    DbgFileEntry *files[127];           // 0x2c
};
// The thread block at offset 8; 0x848 holds the module state (TLS 0x850).
struct DbgThreadState {
    char field_0[0x848];
    DbgModule *module;                 // 0x848
};
extern __declspec(thread) DbgThreadState tls_8;

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned, unsigned, const unsigned short *, int, char *, int, const char *, int *);
extern "C" unsigned long __fastcall DbgNewSourceFile(const char *, unsigned char, unsigned char,
                                                    unsigned char *);
