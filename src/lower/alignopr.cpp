// Lowering: the alignment to require for an operand.
#include "fleet/lower_main.h"

struct OperandAlignSym {
    char pad[0x30];
    unsigned char alignment;
};

// Alignments are kept as the exponent plus one; 0 means none is recorded.
static __forceinline unsigned AlignmentBytes(unsigned char code)
{
    return (unsigned)(1ULL << (unsigned char)(code - 1));
}

// The alignment asked for, lowered to what the operand is known to have, and kept between 1 and maxAlign.
// @ 0x100467d0 forced 0,1,2,3,4,7,8,10,12,5,6~,11,9
unsigned __fastcall LoGetCorrectOprAlignment(Tuple *t, unsigned align, unsigned maxAlign)
{
    switch (t->kind) {
    case 1:
    case 2:
    case 3: {
        unsigned char code = ((OperandAlignSym *)t->sym)->alignment;
        if (code != 0) {
            unsigned bytes = AlignmentBytes(code);
            if (align >= bytes)
                align = bytes;
        }
        break;
    }
    case 5:
        align = 1;
        break;
    case 6:
        align = AlignmentBytes((unsigned char)t->field_3c);
        break;
    }
    if (align < 1)
        align = 1;
    if (align >= maxAlign)
        align = maxAlign;
    return align;
}
