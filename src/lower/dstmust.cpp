// Lowering: whether an instruction's destination has to be a register.
#include "fleet/lower_main.h"

// @ 0x101aab60 open 89% layout: the original tests the class with `sub eax, 0` and `sub eax, 3` where ours has test and cmp; the rest is the order of the blocks, with one shared setne for both comparisons
unsigned char __fastcall LoMdDstMustBeReg(Tuple *t, Tuple *other, int arg)
{
    unsigned op = t->opcode;
    int cls = g_10006909[op * 11];
    switch (cls) {
    case 0:
        return 1;
    case 3:
        return 0;
    }
    if (op > 0x2b2 ? op != 0x32d && op != 0x32f : op == 0x2b2 || op == 0x126 || op <= 0x122 || op == 0x54 || op == 0x56)
        return arg != 0;
    return t->src->kind != 1;
}
