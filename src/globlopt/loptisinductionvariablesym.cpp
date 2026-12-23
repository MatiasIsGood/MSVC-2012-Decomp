// Test whether a symbol has an induction-variable bit in the loop table.
#include "globopt.h"

// One 64-bit word of a sparse bit vector; the list is sorted by key.
#pragma pack(push, 4)
struct SbvNode {
    unsigned key;                               // +0
    unsigned __int64 bits;                      // +4
    SbvNode *next;                              // +0xc
};
#pragma pack(pop)

struct SparseBitVector {
    SbvNode *head;                              // +0
};

struct InnerState {
    char field_0[0xdd84];
    SparseBitVector *inductionVariables;        // +0xdd84
};
extern __declspec(thread) char tls_8[];

extern const unsigned __int64 BIT_masks[];

static __forceinline SbvNode *FindWord(SparseBitVector *vector, unsigned key)
{
    for (SbvNode *node = vector->head; node; node = node->next) {
        if (node->key >= key) {
            if (node->key == key)
                return node;
            return 0;
        }
    }
    return 0;
}

// @ 0x1010ff40 forced 0,3,4,1,2,5,6,8,9,10,11,12,7
unsigned char __fastcall LoptIsInductionVariableSym(tagSYM *sym)
{
    unsigned bit = sym->field_20;
    InnerState *state = (InnerState *)tls_8;
    __assume(state != 0);                       // keeps the address of the state in a register of its own
    SbvNode *node = FindWord(state->inductionVariables, bit & ~63u);
    if (node && (BIT_masks[bit & 63] & node->bits))
        return 1;
    return 0;
}
