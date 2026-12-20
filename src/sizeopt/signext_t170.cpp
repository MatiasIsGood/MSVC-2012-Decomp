// Recognising an instruction that sign-extends the low part of its source.
#include "tuple.h"

extern int __fastcall SmdInstrHiSignExtensionOfLo8(Tuple *);
extern int __fastcall SmdInstrHiSignExtensionOfLo16(Tuple *);
extern int __fastcall SmdInstrHiSignExtensionOfLo32(Tuple *);

extern TupleType g_103f3380;
extern TupleType g_103f3384;
extern TupleType g_103f3388;

// @ 0x10143620 forced 0,1,2,6,3,4,5,7
int __fastcall SzoInstrHiSignExtensionOfLo8(Tuple *t)
{
    unsigned opcode = t->opcode;
    if (opcode && opcode < 0x4f5)
        return SmdInstrHiSignExtensionOfLo8(t);
    if (opcode == 0x514) {
        Tuple *src = t->src;
        unsigned short a = (unsigned short)t->type.bits & 0xfff;
        unsigned short b = (unsigned short)src->type.bits & 0xfff;
        if (a > b && TupleType::EquivType(src->type, g_103f3388))
            return 1;
    }
    return 0;
}

// @ 0x10143820 open layout: the rare 0x514 body is placed after the zero-return block in the original
int __fastcall SzoInstrHiSignExtensionOfLo16(Tuple *t)
{
    unsigned opcode = t->opcode;
    if (opcode && opcode < 0x4f5)
        return SmdInstrHiSignExtensionOfLo16(t);
    if (opcode == 0x514) {
        Tuple *src = t->src;
        unsigned short a = (unsigned short)t->type.bits & 0xfff;
        unsigned short b = (unsigned short)src->type.bits & 0xfff;
        if (a > b && TupleType::EquivType(src->type, g_103f3384))
            return 1;
    }
    return 0;
}

// @ 0x101437d0 open layout: the rare 0x514 body is placed after the zero-return block in the original
int __fastcall SzoInstrHiSignExtensionOfLo32(Tuple *t)
{
    unsigned opcode = t->opcode;
    if (opcode && opcode < 0x4f5)
        return SmdInstrHiSignExtensionOfLo32(t);
    if (opcode == 0x514) {
        Tuple *src = t->src;
        unsigned short a = (unsigned short)t->type.bits & 0xfff;
        unsigned short b = (unsigned short)src->type.bits & 0xfff;
        if (a > b && TupleType::EquivType(src->type, g_103f3380))
            return 1;
    }
    return 0;
}
