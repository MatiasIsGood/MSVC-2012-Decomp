#include "ssa.h"

struct CleanSsaState {
    int nextId;                     // 0x123e0
    Tuple **tuples;                 // 0x123e4
    int *ids;                       // 0x123e8
    int *previous;                  // 0x123ec
};

extern __declspec(thread) CleanSsaState tls_123e0;

// Give `b` the same subset as `a`, and record `t` as that subset's tuple.
// @ 0x1021f040 forced reg _id$1 edx
void CleanSsaMakeSubset(unsigned a, unsigned b, Tuple *t)
{
    int id = tls_123e0.ids[a];
    if (!id) {
        id = tls_123e0.nextId++;
        tls_123e0.ids[a] = id;
    }
    int other = tls_123e0.nextId++;
    unsigned second = b;
    tls_123e0.ids[second] = other;
    tls_123e0.previous[other] = id;
    if (t) {
        Tuple *copy = Tuple::Copy(t, MEMPOOL_DEFAULT);
        copy->next = tls_123e0.tuples[other];
        tls_123e0.tuples[other] = copy;
    }
}
