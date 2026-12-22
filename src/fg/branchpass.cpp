// The branch tuple points at a list of incoming references.
#include "tuple.h"

struct BranchRef {
    void *field_0;
    BranchRef *next;
    int field_8[2];
    Tuple *branch;
    int field_14;
    unsigned long passCount;
};

static __forceinline bool IsBranchOpcode(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// @ 0x10178bb0 forced 0,1,2,15,16,3,4,5,6,12,14~,13/7,8,9,10,11; reg ref ecx; reg branch edx
void FgSetBranchPassCount(Tuple *t, Tuple *stop, unsigned long count)
{
    for (BranchRef *ref = (BranchRef *)t->src; ref && ref != (BranchRef *)stop; ref = ref->next) {
        Tuple *branch = ref->branch;
        unsigned op;
        if (branch->kind == 0x11 && !branch->field_3c && (op = branch->opcode) != 0x54d
            && (op <= 0x5bb || IsBranchOpcode(op)))
            ref->passCount = count;
        else
            ref->passCount = ~0UL;
    }
}
