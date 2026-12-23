// Batch 74: IlOpen (main.obj), dbprint (debug.obj), LiPrint (list.obj).
// build: /GS
#include "symtab.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Basename;

// The module header as main.obj sees it: ilFlags at 0x388.
struct IlModule {
    char field_0[0x388];
    unsigned char ilFlags;
};

// The thread state block at offset 8, seen from main.obj: the module pointer at 0x848 (TLS 0x850).
struct LiStateView {
    char field_0[0x848];
    IlModule *module;
};

void __fastcall BinHeaderGetIl(tagILMAP *, char *);
void __fastcall ilmap_open(unsigned short *, unsigned short *, tagILMAP *);
