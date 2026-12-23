// @ 0x10093940 open 96% regalloc: the TLS struct trick fixes the 0x11534 offsets, but c2 keeps the table pointer in eax with a copy to ecx where ours reloads, and the epilogue pops differ; the tls_index base load also displays unresolved without the original link.
// SymInit: install a new per-function symbol table and its pools (sym.obj).
#include "pool.h"

struct tagSYM;
struct tagBV;
struct tagSYMPOOL;

// The symbol table of the function being compiled (same layout as src/sym/symalloc.cpp).
struct tagBESYMTAB {
    unsigned long nextKey;                  // 0x0
    tagSYMPOOL **blocks;                    // 0x4
    tagSYMPOOL **blocksEnd;                 // 0x8
    tagSYMPOOL **blocksLimit;               // 0xc
    tagSYMPOOL *firstPool;                  // 0x10
    tagSYMPOOL *lastPool;                   // 0x14
    tagSYMPOOL *framePool;                  // 0x18
    tagSYMPOOL *globalPool;                 // 0x1c
    tagSYMPOOL *hashPool;                   // 0x20
    tagSYMPOOL *tempPool;                   // 0x24
    tagSYMPOOL *otherPool;                  // 0x28
    tagSYM *freeTemps;                      // 0x2c
    tagSYM *freeFrame;                      // 0x30
    tagSYM *freeGlobals;                    // 0x34
    tagSYM *freeOther;                      // 0x38
    tagSYM *dummy;                          // 0x3c
    tagBV *frameKeys;                       // 0x40
    tagBV *globalKeys;                      // 0x44
    tagBV *modGlobalKeys;                   // 0x48
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;                     // 0x8
};

struct tagBV {
    char field_0[4];
    unsigned char pool;                     // 0x4
};

struct TlsSymState {
    char field_0[0x11534];
    tagBESYMTAB *symtab;                // thread offset 0x11534: the current symbol table
};
 extern __declspec(thread) TlsSymState tls_state;
tagSYMPOOL *__fastcall SymAllocPool();
tagBV *__fastcall BvAllocPbv(int pool);
tagSYM *__fastcall SymAlloc(unsigned char size);
void __fastcall SbvFreeList(tagBV *);

static __forceinline tagBV *NewBv()
{
    tagBV *bv = BvAllocPbv(0);
    bv->pool = 0;
    return bv;
}

void __fastcall SymInit()
{
    tls_state.symtab = (tagBESYMTAB *)getmem(0, 0x4c);
    tls_state.symtab->blocks = (tagSYMPOOL **)getmem(0, 4000);
    tls_state.symtab->blocksEnd = tls_state.symtab->blocks;
    tls_state.symtab->blocksLimit = tls_state.symtab->blocks + 1000;
    tls_state.symtab->nextKey = 0;
    tls_state.symtab->firstPool = 0;
    tls_state.symtab->lastPool = 0;
    tls_state.symtab->framePool = SymAllocPool();
    tls_state.symtab->globalPool = SymAllocPool();
    tls_state.symtab->tempPool = SymAllocPool();
    tls_state.symtab->otherPool = SymAllocPool();
    tls_state.symtab->hashPool = 0;
    tls_state.symtab->freeTemps = 0;
    tls_state.symtab->freeFrame = 0;
    tls_state.symtab->freeGlobals = 0;
    tls_state.symtab->globalKeys = NewBv();
    tls_state.symtab->modGlobalKeys = NewBv();
    tls_state.symtab->frameKeys = NewBv();
    tls_state.symtab->dummy = SymAlloc(4);
    tls_state.symtab->dummy->kind = 0x10;
    SbvFreeList(tls_state.symtab->frameKeys);
}
