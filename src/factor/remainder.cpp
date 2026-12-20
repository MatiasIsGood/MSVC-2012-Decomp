#include "tuple.h"
Tuple *FactRemConst(Tuple *, Tuple *, unsigned long);
Tuple *OptPeeps(Tuple *, Tuple *);

// @ 0x1004d2d0 forced 0,2,3,4,5,7,9,10,12,11,6,1,8; speed off
Tuple *FactGetRem(Tuple *operand, Tuple *factor, unsigned long opcode, unsigned long wrapper)
{
    Tuple *parent = 0;
    Tuple *expr = operand;
    Tuple *rem = FactRemConst(factor, operand, opcode);
    if (operand->opcode == wrapper) {
        parent = operand;
        operand = operand->src;
    }
    if (operand->opcode == opcode) {
        parent = operand;
        if (opcode == 0x537 || opcode == 0x530)
            operand = operand->src->next;
        else
            operand = operand->src;
        if (operand->opcode == wrapper) {
            parent = operand;
            operand = operand->src;
        }
    }
    if (parent)
        Tuple::ReplaceSrc(parent, operand, rem);
    else {
        expr = rem;
        Tuple::Free(operand);
    }
    return OptPeeps(expr, 0);
}
