// Find a tuple that uses a condition code.
#include "tuple.h"

extern const __int64 Opcode_dope[];

#pragma pack(push, 1)
struct SrcSym {
    char gap[0x37];
    Tuple *tuple;                                   // +0x37, unaligned
};
#pragma pack(pop)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Whether the opcode's table entry has the effect.
static __forceinline bool Has(unsigned op, int effect)
{
    _ReadWriteBarrier();
    return ((unsigned __int64)Opcode_dope[op] & effect) != 0;
}
// @ 0x101b1ab0 forced 0,1,11,12,13,2,3,4,5,6,7,15,16,14/8,9,10; reg _label$1 ecx; blockmove L0#3 off
Tuple *__fastcall MdmCCUsed(Tuple *t)
{
    int count = 0;
    if (t->opcode != 0x103)
        t = t->next;
    for (; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        unsigned op = t->opcode;
        if (!op || op >= 0x4f5)
            continue;
        if (Has(op, 4))
            return t;
        if (Has(op, 2))
            return 0;
        if (op == 0x103) {
            Tuple *label = t->src;
            if (label->kind != 4 || label->opcode != 0x506)
                return 0;
            t = ((SrcSym *)label->field_24)->tuple;
            if (++count > 3)
                return t;
        }
    }
    return 0;
}
