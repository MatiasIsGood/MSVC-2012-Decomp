// Tie the operand positions that must be colored together.
#include "tuple.h"

struct ThreadState {
    char pad_0[0x123ec];
    int disabled;
};
extern __declspec(thread) ThreadState tls_8;
extern const unsigned __int64 Opcode_dope[];

static __forceinline void pairOperand(Tuple *op, unsigned group)
{
    op->operandFlags = (op->operandFlags & ~15u) | group;
}

// @ 0x100d28a0 open 84% layout: the special opcode and paired-register cases are cold. This build combines the first opcode range and shares an exit.
void CmdFlagOpeq(Tuple *t)
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (state->disabled)
        return;
    unsigned op = t->opcode;
    if (op == 0x51b && t->src->field_28 == 0xb9d) {
        pairOperand(t->dst, 2);
        pairOperand(t->src->next, 2);
        return;
    }
    if (!op || op >= 0x4f5 || !(Opcode_dope[op] & 0x40))
        return;

    if (op >= 0x22 && op <= 0x31) {
        pairOperand(t->dst, 1);
        pairOperand(t->src->next->next, 3);
    } else if (op == 0x126 || (op > 0x2b1 && op <= 0x2b3)) {
        if (t->src->kind == KIND_REG) {
            pairOperand(t->dst, 1);
            pairOperand(t->src, 1);
        }
        pairOperand(t->dst->next, 2);
        pairOperand(t->src->next, 2);
    } else if (t->src->kind == KIND_REG) {
        pairOperand(t->dst, 1);
        pairOperand(t->src, 1);
    }
}
