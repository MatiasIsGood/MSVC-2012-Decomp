#include "tuple.h"

struct tagSYM {
    TupleType type;      // 0x00
    char field_4[0x20];
    int field_24;        // 0x24
};

extern TupleType g_103e8184, g_103e8188, g_103e818c;
extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];
int MscOpcodeFaultsIfNotAligned(unsigned long opcode, int alignment);

// @ 0x100ccf80 open 74%
int __fastcall MscCheckSymAlignmentConstraint(unsigned long opcode, tagSYM *sym, unsigned char align)
{
    int ret = 0;
    unsigned n = 16;
    if (sym->field_24 >= 16) {
        n = sym->field_24;
    } else {
        unsigned base = sym->type.BaseType();
        if (sym->type.bits == g_103e8184.bits || sym->type.bits == g_103e8188.bits ||
            sym->type.bits == g_103e818c.bits ||
            (base == 0xc && ((unsigned short)sym->type.bits & 0xfff) <= 16) ||
            (base == 0xd && ((unsigned short)sym->type.bits & 0xfff) <= 16) ||
            (base == 0xe && ((unsigned short)sym->type.bits & 0xfff) <= 16) ||
            base == 5) {
            if ((TupleType::EquivType(sym->type, g_103e818c) ||
                 (base == 0xe && ((unsigned short)sym->type.bits & 0xfff) <= 16)) &&
                (Opcode_dope[opcode] & 0x4000000) && Opcode_oprnum[opcode] >= 3)
                return 0;
        } else {
            return 1;
        }
    }
    unsigned char count = 0;
    unsigned m = n;
    while (m >>= 1)
        count++;
    count++;
    if (align >= count || !MscOpcodeFaultsIfNotAligned(opcode, n))
        ret = 1;
    return ret;
}
