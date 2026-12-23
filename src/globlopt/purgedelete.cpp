// Purging the tuples queued for deletion.
#include "tuple.h"

struct tagGOPTLIST;
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;              // +0x18
    char field_1c[0x5c - 0x1c];
    tagGOPTLIST *definitions;       // +0x5c
    tagGOPTLIST *uses;              // +0x60
};
Tuple *LoptGetDeleteList();
unsigned char LoptIsInductionVariable(Tuple *t);
tagGOPTLIST *GoptListRemove(tagGOPTLIST *list, void *t);

// Keeping the mask in a local gives the original's `and` for the kind test.
static __forceinline int IsSymKind(int kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1015ed10 forced 0,16,1,3,4,5,2~,6,14,7,8,11,12,13,15,17,9,10; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad
void LoptPurgeDeleteList()
{
    while (Tuple *t = LoptGetDeleteList()) {
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (LoptIsInductionVariable(leaf)) {
                tagSYM *sym = leaf->sym;
                sym->uses = GoptListRemove(sym->uses, t);
            }
        }
        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
            if (IsSymKind(leaf->kind) && leaf->sym->definition && leaf->sym == t->next->dst->sym)
                leaf->sym->definition = t->next;
            if (LoptIsInductionVariable(leaf)) {
                tagSYM *sym = leaf->sym;
                sym->definitions = GoptListRemove(sym->definitions, t);
            }
        }
        Tuple::Remove(t, 0);
    }
}
