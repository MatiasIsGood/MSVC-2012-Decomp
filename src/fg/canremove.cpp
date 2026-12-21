// build: ltcg
// Whether a label tuple can be removed.
#include "tuple.h"

#pragma pack(push, 1)
struct BlockBits {
    char pad[0x3f];
    int field_3f;
    char pad2[4];
    unsigned short flags;
};
#pragma pack(pop)

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_10748;

struct LabelMarker {
    int field_0, code;
};

// Both searches leave the zero in edx live across the call.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindPrevInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

// @ 0x10048d50 open 77% regalloc: LTCG permits the zero in edx across both searches with prio t230 first, but this moves the TLS index into esi and the tuple into edi
unsigned char __fastcall FgCanRemoveLabel(Tuple *t)
{
    unsigned char result = 0;
    if (tls_1073c == 2 && tls_10748) {
        Tuple *prev = Tuple::FindPrevInstr(t);
        if (prev && prev->kind == 0x14 && prev->opcode == 0x58f &&
            ((LabelMarker *)prev->field_28)->code == 0xf)
            return 0;
        Tuple *next = Tuple::FindNextInstr(t);
        if (next && next->kind == 0x14 && next->opcode == 0x58f &&
            ((LabelMarker *)next->field_28)->code == 0x10)
            return 0;
    }
    BlockBits *block = (BlockBits *)t->field_2c;
    if (!block->field_3f && !(block->flags & 1))
        result = 1;
    return result;
}
