// DisamRemoveConvert (globlopt.obj): a conversion between operands that are not of base type 5 whose source is
// defined by another instruction of the list: when an instruction between the definition and the conversion uses the
// converted symbol, the use is replaced by a copy of the definition's destination and the conversion is unlinked.
#include "tuple.h"

struct ConvSym {
    char field_0[0x18];
    int field_18;                   // the instruction that defines the symbol
};

unsigned long MapOpcode(unsigned long op);

// The mask in a local, returned by value, keeps the full-width `and` of the original (docs/codegen.md).
static __forceinline int regKindMask(Tuple *operand)
{
    int mask = (1 << operand->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1008b3c0 open 96% schedule: the next instruction and the next use are read before the conversion is unlinked, as in the
// original; left: the build hoists the load of the definition's field_18 into the block that compares it (the original
// compares in memory and loads in the block the branch reaches), saves ebx and edi after the first test, and places
// the blocks of the two loops after the return; no counts line keeps the outer loop rotated and the inner ones as written
void DisamRemoveConvert(Tuple *list)
{
    Tuple *i = list;
    while (i) {
        // The next instruction is read first: the conversion is unlinked below, and the loop goes on from it.
        Tuple *next = i->next;
        if (i->opcode == 0x514) {
            Tuple *dst = i->dst;
            if (((dst->type.bits >> 12) & 0x1f) == 5)
                continue;
            Tuple *src = i->src;
            if (((src->type.bits >> 12) & 0x1f) == 5)
                continue;
            if (!regKindMask(src) || !((ConvSym *)src->sym)->field_18) {
                i->opcode = MapOpcode(0x510);
                continue;
            }
            Tuple *def = (Tuple *)((ConvSym *)src->sym)->field_18;
            if (!regKindMask(dst) || !((ConvSym *)dst->sym)->field_18)
                continue;
            for (Tuple *j = i; j && (j->flags & TUPLE_IS_INSTR); j = j->next) {
                Tuple *s = j->src;
                while (s) {
                    // As above: the use may be unlinked by the replacement, so the next one is read first.
                    Tuple *sNext = s->next;
                    if (regKindMask(s) && ((ConvSym *)s->sym)->field_18 && s->sym == dst->sym) {
                        Tuple::ReplaceSrc(j, s, Tuple::Copy(def->dst, 0));
                        Tuple::Unlink(i);
                    }
                    s = sNext;
                }
            }
        }
        i = next;
    }
}
