#include "tuple.h"
unsigned long MapOpcode(unsigned long);
struct IntegerLiteral {
    char field_0[0x28];
    __int64 value;
};

// @ 0x101b0c10 exact
void FactPushDownMask(Tuple *expr, __int64 mask)
{
    Tuple *inner = expr->src;
    Tuple *constant = inner->next;
    Tuple *rhs = inner->src->next;
    Tuple::UnlinkSrc(expr, constant);
    Tuple::UnlinkSrc(inner, rhs);
    ((IntegerLiteral *)constant)->value = mask;
    Tuple::AppendSrc(expr, rhs);
    Tuple::AppendSrc(inner, constant);
    expr->opcode = MapOpcode(inner->opcode);
    inner->opcode = MapOpcode(0x531);
}
