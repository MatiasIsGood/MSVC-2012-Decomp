// Checking whether a PAS index is conservatively aggregated.
#include "internal.h"

struct ConservEntry {                                   // thread-local list of conservatively aggregated indexes
    ConservEntry *next;                                 // +0
    unsigned pas;                                       // +4
    char pad[8];
    unsigned char flags;                                // +0x10
};
struct ThreadState { char field_0[0xecd0]; ConservEntry *conservative; };
extern __declspec(thread) char tls_0[];

// @ 0x10050f70 forced 0,1,2,3,5/4
void __fastcall ItfCheckConservAggregatePasIndex(unsigned pas, int *outA, int *outB)
{
    ThreadState *state = (ThreadState *)(tls_0 + 8);
    __assume(state != 0);
    ConservEntry *e = state->conservative;
    if (e) {
        do {
            if (e->pas == pas)
                break;
            e = e->next;
        } while (e);
        // A populated table contains an entry for the requested index.
        unsigned f = e->flags;
        *outA = f & 1;
        *outB = (f >> 1) & 1;
    } else {
        *outA = 1;
        *outB = 1;
    }
}
