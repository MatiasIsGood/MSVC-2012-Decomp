// Whether a symbol may not be copied into, from the compiler's bit vector of such symbols.
#include "tuple.h"

struct tagBV;
struct tagSYM {
    char pad_0[0x20];
    unsigned field_20;                             // 0x20
};

// The global optimiser's state is reached through a pointer to offset 8 of the thread's block; the bit vector of
// symbols that may not be copied into sits at 0xdd98 within that state.
extern __declspec(thread) char tls_8[];

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

// @ 0x10199ef0 exact
unsigned char __fastcall LoptCantCopyPropSym(tagSYM *sym)
{
    unsigned long bit = sym->field_20;
    char *state = tls_8;
    __assume(state != 0);
    return SbvTestBit(*(tagBV **)(state + 0xdd98), bit) != 0;
}
