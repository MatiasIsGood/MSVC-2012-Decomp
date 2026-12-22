#include "tuple.h"
extern const unsigned char TupCCSigned[];
unsigned char CCPTupCondcode(Tuple *);
int CgiAllUsesCompareWithZero(Tuple *, int, int *);
int CgiBestMemcmpExpansionMethod(Tuple *, Tuple **, int, int, int *, int *, Tuple **, Tuple **);
Tuple *CgiMemcmpLoop(Tuple *, Tuple **, int, int, int, Tuple *, Tuple *);
Tuple *CgiMemcmpLoopUnroll2(Tuple *, Tuple **, int, int, int, Tuple *, Tuple *);
Tuple *CgiMemcmpUnroll(Tuple *, Tuple **, int, int, int, Tuple *, Tuple *);
Tuple *CgiMemcmpReturnZero(Tuple *);
void CgiBlockIntrinToCallRemoveExtraSources(Tuple *);
Tuple *CgiChangeToCall(Tuple *);

// @ 0x1014e8c0 open 91% regalloc: first and its successor reuse eax instead of retaining first in edx and reloading the successor after the kind test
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
    if (kind != 7 || first->next->field_28 || first->next->field_2c)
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

// @ 0x1014edc0 forced 0,1,2,3,5,11,8,9,10,6,4,7; conv ?CgiMemcmpLoop@@YIPAVTuple@@PAV1@PAPAV1@HHH00@Z dead=3; conv ?CgiMemcmpLoopUnroll2@@YIPAVTuple@@PAV1@PAPAV1@HHH00@Z dead=3
Tuple *CgiMemcmp(Tuple *instr, Tuple **args, int wide, int convert, int *changed)
{
    int width = wide ? 2 : 1;
    int length, stride;
    Tuple *comparison, *consumer;
    switch (CgiBestMemcmpExpansionMethod(instr, args, width, convert, &length, &stride, &comparison, &consumer)) {
    case 0:
        if (convert)
            instr->intrinNum = wide ? 0x34d : 0xa5;
        *changed = 1;
        CgiBlockIntrinToCallRemoveExtraSources(instr);
        return CgiChangeToCall(instr);
    case 1:
        return CgiMemcmpReturnZero(instr);
    case 2:
        return CgiMemcmpUnroll(instr, args, width, length, stride, comparison, consumer);
    case 3:
        return CgiMemcmpLoop(instr, args, width, length, stride, comparison, consumer);
    default:
        return CgiMemcmpLoopUnroll2(instr, args, width, length, stride, comparison, consumer);
    }
}
