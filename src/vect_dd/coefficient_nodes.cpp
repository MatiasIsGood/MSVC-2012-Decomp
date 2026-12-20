#include "vect.h"

class DataDependence {
    static bool DD_SimpleIVExpression(Tuple *);
    static Subscript *DD_CreateNPushSubscript(Tuple *);
    static Coefficient *DD_CreateNPushCoeff(Subscript *, Tuple *);
    static Coefficient *DD_GetCoefficientNode(Tuple *, Tuple *, Coefficient *, int *, Subscript **);
    static Coefficient *DD_GetCoefficientNodeDoubleIV(Tuple *, Tuple *, Coefficient *, int *, Subscript **);
};

// Keep the new node live while numbering it, rather than reloading *sub.
// @ 0x101a0fb0 forced 0,2,5,6,3,4/1; frame align pad; conv ?DD_CreateNPushCoeff@DataDependence@@CIPAUCoefficient@@PAUSubscript@@PAVTuple@@@Z dead=1
Coefficient *DataDependence::DD_GetCoefficientNodeDoubleIV(Tuple *owner, Tuple *expr, Coefficient *current,
                                                           int *count, Subscript **sub)
{
    if (!*sub) {
        Subscript *node = DD_CreateNPushSubscript(owner);
        *sub = node;
        node->number = ++*count;
    }
    if (expr->opcode == 0x52c || expr->opcode == 0x52d) {
        DD_CreateNPushCoeff(*sub, expr);
        return DD_CreateNPushCoeff(*sub, expr);
    }
    return current;
}

// @ 0x101a1150 forced 0,2,4,7,8,9,5,6,3/1; frame align pad; conv ?DD_CreateNPushCoeff@DataDependence@@CIPAUCoefficient@@PAUSubscript@@PAVTuple@@@Z dead=1
Coefficient *DataDependence::DD_GetCoefficientNode(Tuple *owner, Tuple *expr, Coefficient *current,
                                                   int *count, Subscript **sub)
{
    if (!*sub) {
        Subscript *node = DD_CreateNPushSubscript(owner);
        *sub = node;
        node->number = ++*count;
    }
    // The original reads the low byte into al before testing it.
    unsigned char flag = *(const volatile unsigned char *)&expr->field_24;
    if (flag)
        return DD_CreateNPushCoeff(*sub, expr);
    Subscript *node = *sub;
    if (!node->coefficients || DD_SimpleIVExpression(expr))
        return DD_CreateNPushCoeff(node, expr);
    return current;
}
