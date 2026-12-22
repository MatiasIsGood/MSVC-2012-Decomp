// Whether a definition tuple can be folded into its use.
#include "tuple.h"

// @ 0x10066310 forced 0,7,8,12,13~,16,18,11,1,19,20,9,10~,14,15~,17/2,3,4,5,6
int __fastcall NColMdIsFoldableDef(Tuple *t)
{
    unsigned op = t->opcode;
    // The two opcode ranges share the width gate and the source-kind test.
    do {
        if (op > 0x159) {
            if (op < 0x326)
                break;
            if (op > 0x327 && op != 0x32a) {
                if (op != 0x33e && op != 0x342)
                    break;
                if (((unsigned short)t->type.bits & 0xfff) >= 16)
                    break;
            }
        } else if (op == 0x159) {
            if (((unsigned short)t->type.bits & 0xfff) >= 16)
                break;
        } else if (op == 0x114) {
            if (t->src->kind == 5 && ((unsigned short)t->type.bits & 0xfff) == 8)
                return 1;
            break;
        } else if (op <= 0x13a) {
            break;
        } else if (op > 0x13d) {
            if (op == 0x154) {
                if (((unsigned short)t->type.bits & 0xfff) >= 16)
                    break;
            } else if (op != 0x142) {
                break;
            }
        }
        if (t->src->kind != KIND_REG)
            return 1;
    } while (false);
    return 0;
}
