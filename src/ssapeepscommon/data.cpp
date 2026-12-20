#include "ssa.h"

extern __declspec(thread) int tls_index;

struct CleanSsaState {
    int nextId;                     // 0x123e0
    Tuple **tuples;                 // 0x123e4
    int *ids;                       // 0x123e8
    int *previous;                  // 0x123ec
};
extern __declspec(thread) CleanSsaState tls_123e0;

// @ 0x101a05d0 forced reg _copy$1 edi; reg t142 eax; reg t141 eax
void CleanSsaAddToSetData(unsigned set, Tuple *t)
{
    unsigned s = set;
    Tuple *copy = Tuple::Copy(t, MEMPOOL_DEFAULT);
    copy->next = tls_123e0.tuples[s];
    tls_123e0.tuples[s] = copy;
}
