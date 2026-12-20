// Lowering: deciding whether one register operand may stand in for another.
#include "tuple.h"

extern unsigned char g_10006908[];

// @ 0x1018f850 open 87% regalloc: the original keeps the opcode in ecx and keeps the table index as an imul; this build keeps it in eax and folds the index to a constant
int __fastcall LoMdCanReplaceRegWithReg(Tuple *a, Tuple *b)
{
    unsigned op = b->opcode;
    if (op == 0 || op >= 0x4f5)
        return 0;
    if (op != 0x13b)
        return 1;
    Tuple *s = b->src;
    if (s->kind == 6) {
        if (s->src == 0)
            return 1;
        return 0;
    }
    Tuple *d = b->dst;
    if (d->kind != 6)
        return 1;
    if (d->opcode == 0x504)
        return 0;
    return g_10006908[b->opcode * 11] != 2;
}
