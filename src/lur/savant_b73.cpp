// lur.obj: deciding whether an address computation can be hoisted out of a loop.
#include "tuple.h"

// A loop: the link to the loop around it.
struct tagLOOP {
    char pad_0[8];
    tagLOOP *parent;           // 8
};

// A symbol, as far as these functions read it: its class byte, a flag byte and its register number.
struct tagSYM {
    char pad_0[8];
    unsigned char field_8;      // 8: the symbol's class
    char pad_9[2];
    unsigned char field_b;      // b: flags
    char pad_c[0x14];
    unsigned long field_20;     // 20: register number
};

// The descriptor a tuple points at through field_2c: a block that names its loop.
struct BlockLoop {
    char pad_0[0xac];
    tagLOOP *owner;             // 0xac
};

extern const unsigned long RegAttrib[];
void __fastcall LurTryHoistConvert(tagLOOP *, Tuple *);
