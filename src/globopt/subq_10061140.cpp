// Constant folding and copy propagation over one tuple in global optimisation.
#include "tuple.h"

struct tagBLOCK;
struct tagFUNC;

// @ 0x10061140 open 1% partial: source-leaf scan and two opcode tests only; the folding body is not reconstructed
Tuple *__fastcall GoptConstantFold(Tuple *t, tagBLOCK *block, tagFUNC *func)
{
    Tuple *p = t->src;

    if (p != 0) {
        while (p->kind != 7) {
            p = p->next;
            if (p == 0)
                break;
        }
    }
    if (t->opcode == 0x550) {
        // handle
    } else if (t->kind == 0x12) {
        // handle
    }
    return t;
}
