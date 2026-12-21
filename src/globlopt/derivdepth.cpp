// build: ltcg /Ob1
// Find how many derivation steps remove a symbol from its induction variable.
#include "globopt.h"

struct DepNode {
    DepNode *next;                              // +0
    char pad_4[4];
    tagSYM *sym;                                // +8
};

Tuple *__fastcall LoptTupConstK(tagSYM *sym, tagSYM *same);
unsigned char __fastcall LoptRegionConstRequiresReg(Tuple *t);
int __fastcall LoptHasNonIncUse(tagSYM *sym);

// LTCG can reuse the second argument for the recursive call.
struct InductionUse {
    int field_0, kind, field_8;
    Tuple *dep;
};

int __fastcall LoptIsDependentInduc(tagSYM *dep, tagSYM *sym)
{
    InductionUse *use = (InductionUse *)dep->field_1c;
    if (!use)
        return 0;
    switch (use->kind) {
    case 0x539:
    case 0x53b:
        if (use->dep->sym == sym)
            return 1;
    }
    return 0;
}

// @ 0x1015b400 forced 0,3,10,5,6,7,8,9,2,11,12,1,4; counts entry=1000 bi@21.0=0:0:0 fill; speed off; reg best edi; reg node esi
int LoptDerivationDepth(tagSYM *sym, tagSYM *same, int depth)
{
    if (LoptRegionConstRequiresReg(LoptTupConstK(sym, same)))
        return -1;
    int best = LoptHasNonIncUse(sym) ? depth : -1;
    for (DepNode *node = (DepNode *)sym->field_3c; node; node = node->next) {
        if (LoptIsDependentInduc(node->sym, sym)) {
            int d = LoptDerivationDepth(node->sym, sym, depth + 1);
            if (d > best)
                best = d;
        }
    }
    return best;
}
