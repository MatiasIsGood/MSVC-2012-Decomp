// @ 0x10143870 open 94% regalloc: the TLS base takes ebx where the original keeps tls_index, and the profile moves the resize tails to the cold area
// Shortens the instructions of a block to a smaller encoding when that saves bytes (/Os).
#include "tuple.h"

// A register-table entry: the symbol's type word and its definition.
struct tagSYM {
    char field_0[0x10];
    unsigned field_10;                              // 0x10
    char field_14[4];
    Tuple *def;                                     // 0x18
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
    Tuple *end;                                     // 0x20
};

struct tagFUNC {
    char field_0[0x48];
    int baseLine;                                   // 0x48
};

// The compiler's thread state (only the parts this function reads).
struct TLSSTATE {
    char field_0[0xdcb0];
    int lineNumber;                                 // 0xdcb0
    char field_dcb4[8];
    int lineOffset;                                 // 0xdcbc
    char field_dcc0[0xc];
    tagFUNC *func;                                  // 0xdccc
};
extern "C" unsigned long __readfsdword(unsigned long);
extern int tls_index;

#define TBASE(t)  (((t)->type.bits >> 12) & 0x1f)
#define TSIZE(t)  ((unsigned short)((t)->type.bits & 0xfff))
#define TCLASS(t) ((t)->type.bits & 0x1f000)

int __fastcall SzoInstrChangeable(Tuple *t, int size);
int __fastcall SmdResizeWorthIt(Tuple *t, int size);
void __fastcall SzoResizeInstr(Tuple *t, int size);

void __fastcall SzoShortenToWord(tagBLOCK *b)
{
    int simdLimit = 0x10;                           // [ebp-4]
    int wordLimit = 8;                              // [ebp-8]
    void **tls = (void **)__readfsdword(0x2c);
    Tuple *t = b->end->prev;

    while (t != b->first) {
        Tuple *src;

        if (t->kind != 0xd && (t->kind <= 0x10 || t->kind > 0x1b)
            && TBASE(t) != 5 && TBASE(t) != 0xf
            && !(TBASE(t) == 0xc && TSIZE(t) <= simdLimit)
            && !(TBASE(t) == 0xd && TSIZE(t) <= simdLimit)
            && !(TBASE(t) == 0xe && TSIZE(t) <= 0x10)
            && TSIZE(t) <= 8
            && ((src = t->src) == 0 || (TSIZE(src) <= wordLimit && TCLASS(src) != 0x5000))) {
            TLSSTATE *state = (TLSSTATE *)tls[tls_index];
            state->lineOffset = t->line;
            if (t->line != 0)
                state->lineNumber = state->func->baseLine + t->line;

            Tuple *dst = t->dst;
            if (dst != 0 && ((1 << dst->kind) & 6) != 0 && ((tagSYM *)dst->sym)->def != 0
                && TSIZE(t) > 2 && SzoInstrChangeable(t, 2) && SmdResizeWorthIt(t, 2))
                SzoResizeInstr(t, 2);
            dst = t->dst;
            if (((1 << dst->kind) & 6) != 0 && ((tagSYM *)dst->sym)->def != 0
                && TSIZE(t) > 4 && SzoInstrChangeable(t, 4) && SmdResizeWorthIt(t, 4))
                SzoResizeInstr(t, 4);
        }
        t = t->prev;
    }
}
