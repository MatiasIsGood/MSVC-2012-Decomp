// LoMdSrcMustBeReg (lower.obj): whether source number `n` of an instruction has to be in a register. The table at
// the thread's front-end data, 11 bytes per opcode (3 entries for a source that is not a constant, then 3 for a
// constant, indexed by the source's number), says: 0 always; 1 when the first destination is not a register; 2 and 5
// when the first or the second source is not; 3 never; 4 by the kind of the source (3 or 4); 6 by the opcode.
#include "tuple.h"

extern signed char g_1000690a[];

// @ 0x101449e0 open 80% regalloc: the original keeps the source's kind in bl from a push ebx that follows the test of
// `n`, the instruction in edi and `n` in edx, with one local; this build saves the kind and the source in two locals
// and pushes ebx first. The one and the zero it compares with come in bl and cl there, here as immediates. With
// prio n first, reg t edi, reg n edx, reg kind bl and the block order 0,2,3,4,5,13,29,30,28,26,27,6,7,8,9,14,15,
// 16,1,22,21,23,25/10,11,12,24,17,18,19,20 the order is the original's (212 bytes against 191).
unsigned char __fastcall LoMdSrcMustBeReg(Tuple *t, Tuple *src, int n)
{
    unsigned char kind = src->kind;
    if (n > 2)
        return 0;
    switch (g_1000690a[t->opcode * 11 + (kind != 7) * 3 + n]) {
    case 0:
        return 1;
    case 1:
        return t->dst->kind != 1;
    case 2:
        return t->src->kind != 1;
    case 3:
        return 0;
    case 4:
        return (1 << kind) & 0x18;
    case 5:
        return t->src->next->kind != 1;
    default:
        switch (t->opcode) {
        case 0x13e: {
            Tuple *d = t->dst;
            return d->kind != 1 || ((1u << d->type.BaseType()) & 0x1e);
        }
        case 0xf8:
        case 0x170:
            return n != 0 || kind != 7 || src->field_28 >= 0x100;
        default: {
            Tuple *s2 = t->src->next;
            unsigned short size = *(unsigned short *)&s2->type.bits;   // read as 16 bits, as the original does
            if (s2->kind == 1 || (size & 0xfff) == 4)
                return 0;
            return 1;
        }
        }
    }
}
