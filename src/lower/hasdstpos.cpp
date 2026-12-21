// Lowering: make sure a destination position holds a register of the required class.
#include "fleet/lower_main.h"

extern int g_103fa6fc;

struct PosSym { tagSYM *field_0; };

// The mask in a local, returned by value, keeps the full-width `and` of the original (docs/codegen.md).
static __forceinline int regKindMask(unsigned kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1019cbe0 open 93% frame: the original has two unused words (push ecx / push ecx) where this build has one, and its kind tests sit in a block after the return
void __fastcall LoMdHasDstInPos(int pos, Tuple *t, tagSYM *sym)
{
    Tuple *dst = t->dst;
    for (int i = pos - 1; i > 0; i--)
        dst = dst->next;
    if (dst && (regKindMask(dst->kind) || dst->kind == 6)) {
        if (dst->type.bits != (unsigned)g_103fa6fc)
            return;
    }
    Tuple *reg = Tuple::MakeReg(0x4fb, *(TupleType *)sym, sym, sym);
    if (pos == 1) {
        reg->next = t->dst;
        t->dst = reg;
    } else {
        Tuple *prev = t->dst;
        for (int i = pos - 2; i > 0; i--)
            prev = prev->next;
        reg->next = prev->next;
        prev->next = reg;
    }
    *(int *)((char *)reg + 0x1c) |= 0x40;
}
