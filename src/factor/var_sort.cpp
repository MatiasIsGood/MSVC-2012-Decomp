#include "tuple.h"
extern __declspec(thread) unsigned long tls_dc40, tls_dc44;
int FactCmpUseCount(Tuple *, Tuple *);
template<class T> T *MscMergeSort(T *, int (*)(T *, T *), T **);

// @ 0x1016ed30 open 83% inline: writing the two bounds as (op <= 0x53e || op > 0x540) keeps the original's two compares; the whole-program link pushes ecx for the unused merge-sort argument, this file pushes 0. With frame align pad and layout 0,7,1,3,4,6,8,9,14,15,5,10,11,12,13,2 forced, that push is the only difference left.
void FactVarSort(Tuple *expr, unsigned long opcode, unsigned long wrapper)
{
    for (Tuple *src = expr->src; src; src = src->next) {
        Tuple *operand = src->opcode == wrapper ? src->src : src;
        if (operand->opcode == opcode)
            FactVarSort(operand, 0x4f6, wrapper);
    }
    tls_dc44 = wrapper;
    tls_dc40 = opcode;
    unsigned long op = expr->opcode;
    if (op != 0x52e && op != 0x52c) {
        if (op <= 0x530)
            return;
        if (op > 0x533 && (op <= 0x53e || op > 0x540))
            return;
    }
    expr->src = MscMergeSort(expr->src, FactCmpUseCount, (Tuple **)0);
}
