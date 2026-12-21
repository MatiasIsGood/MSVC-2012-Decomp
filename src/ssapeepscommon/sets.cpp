#include "ssa.h"

struct CleanSsaState {
    unsigned nextId;                // 0x123e0
    Tuple **tuples;                 // 0x123e4
    unsigned *ids;                  // 0x123e8
    unsigned *previous;             // 0x123ec
};
extern __declspec(thread) CleanSsaState tls_123e0;

// @ 0x1013f790 forced 0,1,2,5,6,7,9,10,3,4,8; reg t ecx
Tuple *CleanSsaSearchSetForIntConst(unsigned set)
{
    while (set) {
        for (Tuple *t = tls_123e0.tuples[set]; t; t = t->next)
            if (t->kind == 7)
                return t;
        set = tls_123e0.previous[set];
    }
    return 0;
}

// @ 0x101a2920 forced 0,2,1; reg b edi; reg id edx
void CleanSsaAddToSet(unsigned a, unsigned b, Tuple *t)
{
    unsigned id = tls_123e0.ids[a];
    if (!id) {
        id = tls_123e0.nextId++;
        tls_123e0.ids[a] = id;
    }
    tls_123e0.ids[b] = id;
    (void)t;
}
