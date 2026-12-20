// build: ltcg
#include "chain_table.h"
int PpSsaIsMemLeaf(Tuple *, long *);
Tuple *PpSsaHasMemLeaf(Tuple *, long *);
Tuple *PpSsaDefInRange(Tuple *, Tuple *, Tuple *);

// @ 0x101a3870 forced 0~,10,12,13,1,2,3,4,5,6,7,8,9~,11
int PpSsaInterferenceCheckChainTable(Chaintbl &table)
{
    for (int i = 1; i < table.length; ++i) {
        Tuple *store = table.stores[i - 1];
        for (int j = 0; j < table.chains; ++j) {
            Tuple *t = table.entries[j][i - 1];
            if (t == store)
                continue;
            Tuple *leaf = PpSsaHasMemLeaf(t, 0);
            if (leaf && PpSsaDefInRange(store, t->prev, leaf))
                return 0;
        }
    }
    return 1;
}

// As in memleaf.cpp, the linked helper ignores its offset argument.
__declspec(noinline) Tuple *PpSsaHasMemLeaf(Tuple *t, long *)
{
    Tuple *s = t->dst;
    if (PpSsaIsMemLeaf(s, 0))
        return s;
    for (s = t->src; s; s = s->next)
        if (PpSsaIsMemLeaf(s, 0))
            return s;
    return 0;
}
