// GoptOptimizeExpressionRange (globopt.obj): rebuild the expressions of the instructions from first up to last, then run
// the copy propagations over the adds of the range whose destination is a symbol another instruction defines.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(line)

extern __declspec(thread) int tls_dcbc;         // line of the instruction being rebuilt
extern __declspec(thread) int tls_dcb0;         // that line plus the function's base

struct tagFUNC {
    char pad_0[0x48];
    int field_48;                                // the function's base line
};

struct ConvSym {
    char field_0[0x18];
    int field_18;                                // the instruction that defines the symbol
};

// The byte at +0x25 of an instruction, through the word at +0x24: what it says is not known.
static __forceinline unsigned char field25(Tuple *t)
{
    return ((unsigned char *)&t->field_24)[1];
}

Tuple *OptInstrExpr(Tuple *t);
unsigned char GoptLocalForwardCopyPropagation(Tuple *t);
unsigned char GoptLocalReverseCopyPropagation(Tuple *t);

// @ 0x10162290 open 85% schedule: the next instruction is read before OptInstrExpr, as in the original; left: the copy
// propagations are inline where the original has them in a cold piece, fn stays in a register where the original loads
// it again, and the frame has one word less; no counts line moves the block out of line
void GoptOptimizeExpressionRange(Tuple *first, Tuple *last, tagFUNC *fn)
{
    Tuple *end = last->next;
    Tuple *t = first;
    while (t != end) {
        // The next instruction is read first: OptInstrExpr may put another instruction in place of this one.
        Tuple *next = t->next;
        tls_dcbc = Read_line(t);
        if (Read_line(t))
            tls_dcb0 = Read_line(t) + fn->field_48;
        if ((t->flags & TUPLE_IS_INSTR) && field25(t) != 2)
            OptInstrExpr(t);
        t = next;
    }
    for (t = first; t != last->next; t = t->next) {
        if (t->opcode != 0x510)
            continue;
        Tuple *dst = t->dst;
        if (!((1 << dst->kind) & 6) || !((ConvSym *)dst->sym)->field_18)
            continue;
        if (!GoptLocalForwardCopyPropagation(t))
            GoptLocalReverseCopyPropagation(t);
    }
}
