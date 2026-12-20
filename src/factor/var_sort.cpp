#include "tuple.h"
extern __declspec(thread) unsigned long tls_dc40, tls_dc44;
int FactCmpUseCount(Tuple *, Tuple *);
template<class T> T *MscMergeSort(T *, int (*)(T *, T *), T **);

// @ 0x1016ed30 open 78% inline: the original tests 0x53f and 0x540 with two bounds and pushes ecx for the unused merge-sort argument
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
        if (op > 0x533) {
            if (op <= 0x53e)
                return;
            if (op > 0x540)
                return;
        }
    }
    expr->src = MscMergeSort(expr->src, FactCmpUseCount, (Tuple **)0);
}
