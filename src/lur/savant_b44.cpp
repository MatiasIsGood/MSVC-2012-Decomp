// Secondary-IV stride checks and reduction code of the unroller (lur.obj).
#include "tuple.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagBV;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

// A symbol, as far as these functions read it.
struct tagSYM {
    char pad_0[0xc];
    int field_c;                    // 0xc
};

// A basic block. Only the fields these functions read are named.
struct tagBLOCK {
    tagBLOCK *loopNext;             // 0x0: the next block of the loop body
    char pad_4[8];
    char field_c[0x10];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
    char pad_24[0x78];
    tagBV *dominators;              // 0x9c
    tagBV *postDominators;          // 0xa0
    char pad_a4[0x14];
    int number;                     // 0xb8
};

struct LurExit {
    tagBLOCK *block;                // 0
    LurExit *next;                  // 4
};

// A node of a reduction-exit list: the instruction, and the next node.
struct ReductionExit {
    char field_0[4];
    Tuple *field_4;                 // 4
    char field_8[4];
    ReductionExit *next;           // 0xc
};

// A cell of one of the reduction lists that the thread block keeps.
struct tagCONS_CELL {
    Tuple *first;                   // 0
    Tuple *copied;                  // 4
    tagCONS_CELL *next;             // 8
};

// A secondary induction variable: two tuples, and the next one.
struct tagSEC {
    Tuple *field_0;                 // 0
    Tuple *field_4;                 // 4
    char pad_8[0xc];
    tagSEC *field_14;               // 0x14
};

struct tagLUR {
    char pad_0[0x44];
    Tuple *field_44;                // 0x44
    Tuple *field_48;                // 0x48
    char pad_4c[0xc];
    ReductionExit *reductions;      // 0x58
};

struct tagLOOP {
    char pad_0[0x14];
    tagBLOCK *header;               // 0x14
    tagBLOCK *latch;                // 0x18
    char pad_1c[8];
    LurExit *exits;                 // 0x24
    char pad_28[0x18];
    tagLUR *lur;                    // 0x40
    tagSEC *secondaryIvs;           // 0x44
};

// The thread's reduction-renaming lists: the array of per-exit lists starts 8 bytes into the
// thread-local object at 0xf054.
struct ReductionRenaming {
    int field_0;                    // 0xf054
    int field_4;                    // 0xf058
    tagCONS_CELL *lists[0x20];       // 0xf05c
};

extern __declspec(thread) ReductionRenaming tls_f054;

unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall LurRestoreIvStrides(tagLOOP *loop);
int __fastcall LurCanRenameSecondaryIV(tagSEC *sec);
unsigned __cdecl __allmul(unsigned a, unsigned b, unsigned c, unsigned d);

// Whether the tuple uses a symbol with the same identifier as the IV's.
static __forceinline int UsesIvSym(Tuple *t, Tuple *iv)
{
    for (Tuple *s = t->src; s; s = s->next)
        if (s->kind == 2 && s->sym->field_c == iv->sym->field_c)
            return 1;
    return 0;
}
