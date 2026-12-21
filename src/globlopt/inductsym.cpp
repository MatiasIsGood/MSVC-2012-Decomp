// Test whether a symbol has an induction-variable bit in the loop table.
#include "globopt.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct InductNode {
    unsigned key;                               // +0
    unsigned low;                               // +4
    unsigned high;                              // +8
    InductNode *next;                           // +0xc
};

struct InductTable {
    InductNode *head;                           // +0
};

struct InnerState {
    char pad_0[0xdd84];
    InductTable *table;                         // +0xdd84
};
extern __declspec(thread) InnerState tls_8;

extern const unsigned __int64 BIT_masks[];

// @ 0x1010ff40 open 67% regalloc: counts entry=1000 bi@1.0=0:0:0 fill and speed off recover the loop head; with node in edx the high mask stays in esi and the low node word loads separately
unsigned char LoptIsInductionVariableSym(tagSYM *sym)
{
    unsigned idx = sym->field_20;
    InnerState *state = &tls_8;
    __assume(state != 0);
    InductNode *node = state->table->head;
    unsigned bucket = idx & 0xffffffc0;
    while (node && node->key < bucket)
        node = node->next;
    if (node) {
        if (node->key != bucket)
            return 0;
    } else {
        node = 0;
    }
    if (node) {
        unsigned __int64 mask = BIT_masks[idx & 63];
        _ReadWriteBarrier(); // Load both halves of the mask before the node bits.
        if (((unsigned)mask & node->low) | ((unsigned)(mask >> 32) & node->high))
            return 1;
    }
    return 0;
}
