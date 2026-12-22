#include "fleet/tuple_s003.h"

int MscIsTupCopy(Tuple *t, int n);
unsigned char MscAvoidGlobalRefetching(Tuple *src);

// A copy from memory can head off either DDS pattern if the source is costly to reload.
// @ 0x1017ad80 open 97% regalloc: conv MscIsTupCopy dead=1 removes both edx setups but the result still lives in edi across the second call instead of starting in ecx after it
int NColDdsMatchPatternY(Tuple *t)
{
    if (MscIsTupCopy(t, 0) && t->dst->kind == KIND_REG &&
        (t->src->kind == 6 || t->src->kind == 2) && MscAvoidGlobalRefetching(t->src))
        return 0;
    // Recheck the copy after the refetch test. Only a kind-2 source with a single destination qualifies.
    int copy = MscIsTupCopy(t, 0);
    int found = 0;
    if (copy && t->dst->kind == KIND_REG) {
        unsigned char kind = t->src->kind;
        if ((kind == 6 || kind == 2) && kind == 2 && !t->dst->next)
            found = 1;
    }
    return found;
}
