// Whether the label at the head of a block has a fall-through predecessor.
#include "tuple.h"

#pragma pack(push, 1)
struct BranchInfo { char pad[0x37]; Tuple *target; };
#pragma pack(pop)

static __forceinline bool IsBranchOpcode(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// @ 0x1017d6d0 forced 0,1,3,4,5,6,12,13,14,2,16,15/7,8,9,10,11
unsigned char FgLabelHasFallThrough(Tuple *label)
{
    Tuple *prev = Tuple::FindPrevLabelOrInstr(label);
    if (prev) {
        if (prev->kind == 0xf)
            return 0;
        if (prev->kind == 0x11 && !prev->field_3c) {
            unsigned op = prev->opcode;
            if (op != 0x54d && (op <= 0x5bb || IsBranchOpcode(op))) {
                if ((prev->flags & 8) || !Tuple::HasBranchLabel(prev))
                    return 0;
                if (((BranchInfo *)prev->src->sym)->target != label)
                    return 0;
            }
        }
    }
    return 1;
}
