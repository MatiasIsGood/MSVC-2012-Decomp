// Whether the result of a memory comparison is only compared with zero, so its flags can be used directly.
#include "tuple.h"
extern const unsigned char TupCCSigned[];
unsigned char CCPTupCondcode(Tuple *);
int CgiAllUsesCompareWithZero(Tuple *, int, int *);

// @ 0x1014e8c0 forced 0,6,13,14,7,8,9,10,11,12,1,2,4,5~,3
int CgiCanUseComparison(Tuple *instr, Tuple **comparison, Tuple **consumer, unsigned char *condition)
{
    Tuple *use = Tuple::FindUse(instr, 0);
    Tuple *next = instr->next;
    while (next != use && (next->flags & TUPLE_IS_INSTR) &&
           (next->opcode == 0x13b || next->opcode == 0x114))
        next = next->next;
    if (use != next || use->opcode != 0x32)
        return 0;
    Tuple *first = use->src;
    unsigned char kind = first->next->kind;
    // the original loads the operand again here
    Tuple *zero = kind == 7 ? *(Tuple *volatile *)&first->next : 0;
    if (kind != 7 || zero->field_28 || zero->field_2c)
        return 0;
    Tuple *test = Tuple::FindUse(next, 0);
    unsigned char cc = CCPTupCondcode(test);
    if (cc != TupCCSigned[cc] || !CgiAllUsesCompareWithZero(instr, 1, 0))
        return 0;
    *comparison = use;
    *consumer = test;
    *condition = cc;
    return 1;
}
