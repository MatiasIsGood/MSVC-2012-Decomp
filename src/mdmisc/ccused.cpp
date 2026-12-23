// Find a tuple that uses a condition code.
#include "tuple.h"

extern const __int64 Opcode_dope[];

#pragma pack(push, 1)
struct SrcSym {
    char gap[0x37];
    Tuple *tuple;                                   // +0x37, unaligned
};
#pragma pack(pop)

// @ 0x101b1ab0 open 90% layout: with cse L13#3 off (the table is read once per test) only the loop rotation and the register of src differ
Tuple *__fastcall MdmCCUsed(Tuple *t)
{
    int count = 0;
    if (t->opcode != 0x103)
        t = t->next;
    for (; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        unsigned op = t->opcode;
        if (op == 0 || op >= 0x4f5)
            continue;
        if (Opcode_dope[op] & 4)
            return t;
        if (Opcode_dope[op] & 2)
            return 0;
        if (op == 0x103) {
            Tuple *src = t->src;
            if (src->kind != 4 || src->opcode != 0x506)
                return 0;
            t = ((SrcSym *)src->field_24)->tuple;
            if (++count > 3)
                return t;
        }
    }
    return 0;
}
