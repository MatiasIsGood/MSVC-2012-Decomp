#include "tuple.h"

void __fastcall FgRemoveDeadCodeBeforeBranch(Tuple *t);

// @ 0x1007cd00 forced 0,1,2,9,8/3,4,5,6,7
// The upper bound reads t->opcode directly so the two bounds stay separate comparisons
// (op > 0x5bb then op < 0x71d); op < 0x71d is tested ahead of the exception set
// {0x627,0x63f,0x6ae,0x6af} in the cold block.
void __fastcall FgRemoveBranch(Tuple *t)
{
    if (t->field_3c != 0) {
        FgRemoveDeadCodeBeforeBranch(t);
    } else {
        unsigned op = t->opcode;
        if (op == 0x54d || (op > 0x5bb && (unsigned)t->opcode < 0x71d &&
                            op != 0x627 && op != 0x63f &&
                            op != 0x6ae && op != 0x6af))
            FgRemoveDeadCodeBeforeBranch(t);
    }
    Tuple::RemoveBranch(t);
}
