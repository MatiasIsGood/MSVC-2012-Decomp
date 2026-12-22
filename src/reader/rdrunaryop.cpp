// Unary arithmetic tuple reader helper.
// Whole-program link knows *stack cannot alias RdrTopStackDst's outgoing TupleType stack slot.
// build: ltcg
#include "tuple.h"

struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
    int field_c;
    Tuple *list;
    tagTUPSTACK *prelist, *postlist;
};

extern TupleType g_103ea4cc, g_103ea4bc;
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
TupleType type_aryth(TupleType, TupleType);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);

// @ 0x10164be0 forced frame align pad
__declspec(noinline) void RdrUnaryOp(tagTUPSTACK **stack, unsigned long opcode)
{
    TupleType type;
    Tuple *src = RdrTopStackDst(*stack, 0, g_103ea4cc);
    type = type_aryth(src->type, g_103ea4bc);
    RdrAddCvts(&src, type, &(*stack)->tail);
    (*stack)->tail = Tuple::MakeTmpUnary(opcode, src->type, src, Tuple::InsertListAfter, (*stack)->tail);
}

// Stand-in caller (mirrors reader.obj call sites passing a caller-frame stack pointer)
// so LTCG alias analysis disambiguates *stack from the outgoing TupleType argument slot.
void RdrUnaryOpCallerStandin(tagTUPSTACK **s, unsigned long op)
{
    tagTUPSTACK *local = *s;
    RdrUnaryOp(&local, op);
    *s = local;
}
