#include "tuple.h"

extern __declspec(thread) unsigned long tls_dc40; // factoring opcode
extern __declspec(thread) unsigned long tls_dc44; // unary wrapper
extern __declspec(thread) int tls_f6ec;
Tuple *OptLiftSrc(Tuple *, Tuple *);
Tuple *OptInsertUnary(unsigned long, Tuple *, Tuple *);
Tuple *OptPeeps(Tuple *, Tuple *);
int FactCmpConst(Tuple *, Tuple *);
template<class T> T *MscMergeSort(T *, int (*)(T *, T *), T **);

// @ 0x100af010 open 71% regalloc: keeps the wrapper opcode in a register across the factor test instead of reloading it from TLS
Tuple *FactGetFactor(Tuple *expr)
{
    if (expr->opcode == tls_dc44)
        expr = expr->src;
    if (expr->opcode == tls_dc40) {
        if (expr->opcode == 0x537 || expr->opcode == 0x530)
            expr = expr->src->next;
        else
            expr = expr->src;
        if (expr->opcode == tls_dc44)
            expr = expr->src;
    }
    return expr;
}

// @ 0x1016ecc0 forced 0,1,2,4,5,7,8,9,10,6,3; conv ??$MscMergeSort@VTuple@@@@YIPAVTuple@@PAV0@P6IH00@ZPAPAV0@@Z dead=2; frame align pad
void FactConstSort(Tuple *expr, unsigned long opcode, unsigned long wrapper)
{
    for (Tuple *src = expr->src; src; src = src->next) {
        Tuple *operand = src->opcode == wrapper ? src->src : src;
        if (operand->opcode == opcode)
            FactConstSort(operand, 0x4f6, wrapper);
    }
    if (Tuple::IsOpcodeCommutative(expr->opcode))
        expr->src = MscMergeSort(expr->src, FactCmpConst, (Tuple **)0);
}

// As in OptInsertUnary the linked unary opcode is always 0x516.
// @ 0x10170f70 open 87% inline: passes the specialized opcode in ecx to OptInsertUnary and sinks the esi save into the lift loop
Tuple *FactUnary(Tuple *expr, Tuple *parent, unsigned long)
{
    for (Tuple *src = expr->src; src; src = src->next)
        if (src->opcode != 0x516)
            return expr;
    Tuple *next;
    for (Tuple *src = expr->src; src; src = next) {
        next = src->next;
        OptLiftSrc(src, expr);
    }
    Tuple *unary = OptInsertUnary(0x516, expr, parent);
    tls_f6ec = 1;
    return OptPeeps(unary, parent);
}
