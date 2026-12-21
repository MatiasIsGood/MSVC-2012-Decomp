// Classify an instruction for the decoder by opcode, operands and memory use.
#include "tuple.h"
#include "sym.h"

enum { KIND_INT_CONST = 7 };

extern unsigned RegAttrib[];
int __fastcall SchmdHasMemoryAccesses(Tuple *t, int which, int scanSrc);

// @ 0x100e6520 open 89% layout: the 0x163 type test uses eax instead of ecx, and the 0x151 and shift cases stay inline instead of in the cold piece
int __fastcall SchmdDecoderCallbacks(Tuple *t)
{
    unsigned opcode = t->opcode;
    if (opcode == 0x163) {
        switch ((unsigned short)t->type.bits & 0xfff) {
        case 1: return 1;
        case 2: return 3;
        }
        return 2;
    }
    if (opcode > 0x163) {
        if (opcode == 0x200 || opcode == 0x203) {
            unsigned char kind = t->src->next->kind;
            // As in SchmdPortCallbacks, the constant check reloads the second operand.
            if (kind == KIND_INT_CONST
                && (kind == KIND_INT_CONST ? (unsigned char)(*(Tuple *volatile *)&t->src->next)->field_28 : 0) == 1)
                return 1;
            return 3;
        }
        if (opcode != 0x328)
            return SchmdHasMemoryAccesses(t, 1, 0) ? 1 : 2;
    }
    switch (opcode) {
    case 0xf5:
        switch ((unsigned short)t->type.bits & 0xfff) {
        case 1: return 1;
        case 2: return 3;
        }
        return 1;
    case 0x13e:
    case 0x328:
        if (SchmdHasMemoryAccesses(t, 1, 0))
            return 1;
        if (t->src->kind == KIND_REG) {
            unsigned type = t->src->type.BaseType();
            if (type == 1 || type == 2)
                return 3;
        }
        return 2;
    case 0x151:
        if (t->dst->kind == KIND_REG && (RegAttrib[t->dst->reg->field_20] & 2))
            return 3;
        return 1 + (SchmdHasMemoryAccesses(t, 1, 0) != 0);
    default:
        return SchmdHasMemoryAccesses(t, 1, 0) ? 1 : 2;
    }
}
