// @ 0x100a42e0 open 10% partial: only the entry block is reconstructed exactly (FuncTooBig early return, the two getmem(8,0x1000) tables at tls 0xecb4/0xecc8, the counter/chain resets, and the symbol-table walk clearing +0x38 for every slot whose +8 kind is not 0x10, stride 0x64); the 1385-byte CSE body (jump-table opcode dispatch, ItfCSEGetLeafVal/ItfCSEGetNextValNum value numbering, ItfCSERememberEqIndir/ItfCSERewriteInterf, ItfCSEClearInfo, ItfIndirPasIsPtr/FP) is not reconstructed - the 2005 source exists (interf.c line 6535) but is itself unmatched and much smaller than the 2012 code
#include <intrin.h>

// Thread state fields this function uses, at the offsets the original code shows.
struct ThreadState {
    char pad_0[0xec70];
    int funcTooBig;                 // 0xec70
    char pad_ec74[0x40];
    void *valueTable;               // 0xecb4
    void *symValued;                // 0xecb8
    void *symValuedLast;            // 0xecbc
    void *symValuedFreedList;       // 0xecc0
    unsigned valueCounter;          // 0xecc4
    void *eqIndirTable;             // 0xecc8
    unsigned eqIndirNumber;         // 0xeccc
    char pad_ecd0[0x2864];
    void *beSymTab;                 // 0x11534
};
extern "C" unsigned long _tls_index;

struct TagPool {
    TagPool *next;                  // 0
    char *bump;                     // 4
    char *slot;                     // 8? (read through +0xc in the listing's loop base)
};
struct TagSymTab {
    char field_0[0x10];
    TagPool *poolHead;              // 0x10
};

struct tagFUNC {
    char field_0[8];
    struct Fg *fg;                  // 8
};
struct Fg {
    struct Graph *g;                // 0
};
struct Graph {
    char field_0[0x1c];
    struct Tuple *first;            // 0x1c
};

char *__fastcall getmem(unsigned pool, unsigned size);

// Common-subexpression value tracking for interface calls (interf.obj).
void __fastcall ItfCSERefineInfo(tagFUNC *f)
{
    ThreadState *tls = *(ThreadState **)((char *)__readfsdword(0x2c) + _tls_index * 4);
    if (tls->funcTooBig != 0)
        return;
    tls->valueTable = getmem(8, 0x1000);
    tls->eqIndirTable = getmem(8, 0x1000);
    tls->eqIndirNumber = 0;
    tls->symValued = 0;
    tls->symValuedLast = 0;
    tls->symValuedFreedList = 0;
    tls->valueCounter = 1;

    // Clear the value number of every live symbol in the symbol table.
    int zero = 0;
    for (TagPool *pool = ((TagSymTab *)tls->beSymTab)->poolHead; pool; pool = pool->next) {
        for (char *s = (char *)pool + 0xc; s < pool->bump; s += 0x64) {
            if (*(unsigned char *)(s + 8) != 0x10)
                *(int *)(s + 0x38) = zero;
        }
    }
}

