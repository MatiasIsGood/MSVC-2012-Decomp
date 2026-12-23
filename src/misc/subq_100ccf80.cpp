// @ 0x100ccf80 open 55%
// The alignment constraint of a symbol used by an instruction: the symbol's type class
// decides how much alignment it needs, and the opcode's dope bits decide whether the
// instruction faults when it is not aligned.
#include "tuple.h"

struct tagSYM {
    unsigned type;                                 // 0x00 (TupleType bits)
    char field_4[8];
    tagSYM *base;                                  // 0x0c
    char field_10[8];
    Tuple *def;                                    // 0x18
    int field_1c;                                  // 0x1c
    int number;                                    // 0x20
    int field_24;                                  // 0x24
};

extern const long long Opcode_dope[];
extern const char Opcode_oprnum[];
extern unsigned g_103e8184, g_103e8188, g_103e818c;

unsigned char __fastcall EquivType(tagSYM *a, unsigned type);
int __fastcall MscOpcodeFaultsIfNotAligned(unsigned long opcode, int alignment);

int __fastcall MscCheckSymAlignmentConstraint(unsigned long op, tagSYM *sym, unsigned char alignment)
{
    unsigned mask = 0xfff;
    unsigned align = 0x10;
    unsigned type = sym->type;
    unsigned size = type & mask;
    if (sym->field_24 >= (int)align) {
        if (size > (unsigned)sym->field_24) {
            if ((Opcode_dope[op] & 0x4000000) != 0 && Opcode_oprnum[op] >= 3)
                return 0;
        }
        return 1;
    }
    if (type == g_103e8184 || type == g_103e8188 || type == g_103e818c)
        return 1;
    switch ((type >> 12) & 0x1f) {
    case 0xc:
        if (size > align && !EquivType(sym, g_103e818c))
            return 1;
        break;
    case 0xd:
        if (size > align)
            return 1;
        break;
    case 0xe:
        if (size > align)
            return 1;
        break;
    case 5:
        return 1;
    default:
        return 1;
    }
    unsigned v = align;
    int n = 0;
    do {
        n++;
        v >>= 1;
    } while (v != 0);
    n++;
    if (alignment < (unsigned char)n && MscOpcodeFaultsIfNotAligned(op, (int)v))
        return 0;
    return 1;
}
