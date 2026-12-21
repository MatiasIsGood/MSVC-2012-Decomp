// Test whether a symbol has an induction-variable bit in the loop table.
// @ 0x1010ff40 open 73% regalloc: the bucket register, the mask-half register pairing and the loop block structure differ from the original; additionally the original emits `add eax, 8` because its tls_8 sits at TLS-block offset +8, which an isolated per-file compilation cannot reproduce (tls_8 lands at offset 0 and constant offsets fold), so byte-exact/layout is out of reach from source alone.
#include "globopt.h"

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

extern const unsigned __int64 BIT_masks[];        // low 32 bits of each mask, 8-byte stride
extern const unsigned __int64 g_100013b4[];       // high 32 bits of each mask, 8-byte stride

unsigned char __fastcall LoptIsInductionVariableSym(tagSYM *sym)
{
    unsigned idx = sym->field_20;
    InnerState *state = &tls_8;
    InductNode *node = state->table->head;
    unsigned bucket = idx & 0xffffffc0u;
    while (node && node->key < bucket)
        node = node->next;
    if (!node || node->key != bucket)
        return 0;
    unsigned mask_low = (unsigned)BIT_masks[idx & 63u];
    unsigned mask_high = (unsigned)g_100013b4[idx & 63u];
    if ((mask_low & node->low) | (mask_high & node->high))
        return 1;
    return 0;
}
