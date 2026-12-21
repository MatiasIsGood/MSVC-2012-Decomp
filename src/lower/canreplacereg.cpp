// Lowering: deciding whether one register operand may stand in for another.
#include "tuple.h"

extern unsigned char g_10006908[];

// @ 0x1018f850 forced 0,1,2,3,7,4,8,5,6,9,10
int __fastcall LoMdCanReplaceRegWithReg(Tuple *a, Tuple *b)
{
    unsigned op = b->opcode;
    if (op == 0 || op >= 0x4f5)
        return 0;
    if (op == 0x13b) {
        Tuple *t = b->src;
        if (t->kind == 6) {
            if (t->opcode == 0x504 && t->src != 0)
                return 0;
        } else {
            t = b->dst;
            if (t->kind == 6 && t->opcode == 0x504 && t->src != 0)
                return 0;
        }
    }
    return g_10006908[b->opcode * 11] != 2;
}
