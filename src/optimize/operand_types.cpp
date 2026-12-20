#include "tuple.h"

struct IntLeaf {
    char field_0[0x28];
    __int64 value;
};
struct SizeWord {
    unsigned short size : 12;
};

struct tagSYM {
    TupleType type;
    char field_4[8];
    tagSYM *equiv;
    tagSYM *nextEquiv;
    int field_14;
    Tuple *definition;
    char field_1c[8];
    unsigned size;
};
extern unsigned g_103e81fc; // single precision
Tuple *OptShiftRightByOffset(Tuple *, int);
Tuple *OptPeeps(Tuple *, Tuple *);
void OptRenameLeafTmpRegs(Tuple *);
void SymSetSyDef(tagSYM *, Tuple *);

// @ 0x101700b0 forced 0,1,2,3,5,6,10,11,4,8,9,7; speed off; reg expr ebx; reg shift edi
Tuple *OptExtractUnsigned(Tuple *expr, Tuple *parent)
{
    Tuple *src = expr->src;
    Tuple *mask = src->next;
    if (mask->kind != 7 || mask->type.BaseType() == 1)
        return 0;
    int width;
    if (((IntLeaf *)mask)->value == 0xff)
        width = 1;
    else if (((IntLeaf *)mask)->value == 0xffff)
        width = 2;
    else
        return 0;
    Tuple *shift = OptShiftRightByOffset(src, width);
    if (!shift)
        return 0;
    Tuple::RemoveSrc(expr, mask);
    OptPeeps(expr, parent);
    return shift;
}

// @ 0x101a86d0 open 91% regalloc: keeps the parent in ebx and the temporary destination in esi rather than esi and edx
Tuple *OptPopParenConvert(Tuple *paren)
{
    Tuple *convert = paren->src;
    if (convert->opcode != 0x514 || convert->src->type.bits != g_103e81fc)
        return paren;
    Tuple *result = paren->dst;
    paren->type.bits = g_103e81fc;
    Tuple *tmp = convert->dst;
    paren->dst = tmp;
    convert->dst = result;
    tmp->sym->definition = paren;
    result->sym->definition = convert;
    tmp->type.bits = g_103e81fc;
    tmp->sym->type.bits = g_103e81fc;
    tmp->sym->size = 4;
    Tuple *operand = convert->src;
    convert->src = tmp;
    paren->src = operand;
    return convert;
}

// @ 0x101aecf0 open 88% frame: omits the ebp frame and both spare words, tests the destination kind in al
void OptRenameTmpRegs(Tuple *expr)
{
    Tuple *dst = expr->dst;
    if (((1u << dst->kind) & 6) && dst->sym->definition) {
        Tuple *tmp = Tuple::MakeTmpReg(dst->type);
        Tuple::ReplaceDst(expr, expr->dst, tmp);
        tagSYM *sym = tmp->sym;
        if (sym->equiv->nextEquiv)
            SymSetSyDef(sym, expr);
        else
            sym->definition = expr;
    }
    for (Tuple *src = expr->src; src; src = src->next) {
        if (src->flags & TUPLE_IS_INSTR)
            OptRenameTmpRegs(src);
        else
            OptRenameLeafTmpRegs(src);
    }
}

static __forceinline unsigned ByteSize(Tuple *expr)
{
    return ((SizeWord *)&expr->type)->size;
}

// The linked function specializes its long argument to LONG_MIN.
// @ 0x1016ff00 forced 0,1,2,3,4,5,7,8,6
__int64 OptAdjustLongVal(Tuple *expr, long)
{
    const long minimum = -2147483647L - 1;
    unsigned short size = ByteSize(expr);
    if (size == sizeof(long))
        return minimum;
    unsigned __int64 value;
    if (size > sizeof(long)) {
        value = minimum;
        for (unsigned i = ByteSize(expr) - sizeof(long); i; --i)
            value <<= 8;
    } else {
        value = minimum >> (8 * (sizeof(long) - ByteSize(expr)));
    }
    return value;
}
