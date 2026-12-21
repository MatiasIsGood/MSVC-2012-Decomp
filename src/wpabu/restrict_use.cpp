#include "tuple.h"
enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };
Tuple *WpaBUFindUse(Tuple *, Tuple **);
int WpaBUIsTempSDSU(Tuple *);
int WpaBUOpargIsRestrict(Tuple *, int, WPA_PHASE);

// @ 0x1010e6a0 forced 0,1,2,3,4,5,19,20,11,12,13,15,18,6,7,8,9,10,16,17,14~
int WpaBUTupUsedInRestrictSafeContextOnly(Tuple *t, int allowCopy, int arithmetic, WPA_PHASE phase)
{
    // The out parameter reuses the incoming arithmetic flag's stack slot.
    int seenArithmetic = arithmetic;
    Tuple *&operand = reinterpret_cast<Tuple *&>(arithmetic);
    do {
        operand = 0;
        Tuple *dst = t->dst;
        if (t->opcode == 0x53d)
            return 1;
        if (!dst || dst->next)
            return 0;
        t = WpaBUFindUse(dst, &operand);
        if (!t)
            return 0;
        if (operand->operandFlags & 0x80)
            return 1;
        switch ((unsigned)t->opcode) {
        case 0x50d:
            if (seenArithmetic)
                return 0;
            return WpaBUOpargIsRestrict(t, 0, phase);
        case 0x510:
            if (!allowCopy || !WpaBUIsTempSDSU(t))
                return 0;
            break;
        case 0x52c: case 0x52d:
            seenArithmetic = 1;
            allowCopy = 0;
            break;
        case 0x53d:
            return 1;
        default:
            return 0;
        }
    } while (t);
    return 0;
}
