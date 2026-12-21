// Aliases prevent single-use copy propagation of reaching definitions.
#include "cse_cprop.h"

struct PasWord { unsigned lo, hi; };
struct PasGroup {
    char pad_0[0x38];
    tagGOPTLIST *members;
};
extern __declspec(thread) unsigned tls_ec48;
extern __declspec(thread) PasWord *tls_ec1c;
extern __declspec(thread) tagGOPTLIST **tls_ebf0;

// @ 0x1010da20 open 79% layout: the empty group and completed list share an exit in this build. The original gives the empty group a separate tail
void __fastcall GoptSingleUseCpropAliasRefIndex(unsigned index)
{
    // The remap path reads the PAS limit again for the subtraction.
    if (index >= *(volatile unsigned *)&tls_ec48)
        index = tls_ec1c[(index - tls_ec48) * 2].lo;
    tagGOPTLIST *node = tls_ebf0[index];
    tagGOPTLIST *group = 0;
    while (node) {
        tagSYM *sym = node->sym;
        if (sym->storage == 0xc) {
            group = node;
            node = ((PasGroup *)sym)->members;
            if (!node) {
                node = group->next;
                group = 0;
                continue;
            }
            sym = node->sym;
        }
        if (sym->isCandidate) {
            for (tagGOPTLIST *def = sym->defs; def; def = def->next)
                def->tuple->cseState = 0xb;
        }
        node = node->next;
        if (!node && group) {
            node = group->next;
            group = 0;
        }
    }
}
