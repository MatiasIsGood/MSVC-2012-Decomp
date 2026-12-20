// Strength-reduction candidate checks.
#include "tuple.h"

// A node of the list of uses recorded on a multiplication tuple.
struct MulUseNode {
    MulUseNode *next;   // +0
    Tuple *use;         // +4
};

struct MulUseList {
    char field_0[0x5c];
    MulUseNode *head;   // +0x5c
};

// @ 0x101a5530 exact
int LoptSrcIsBadSRCandidateMul(Tuple *t)
{
    if ((t->type.bits & 0x1f000) != 0x2000)
        return 0;
    MulUseNode *node = ((MulUseList *)t->field_24)->head;
    unsigned short mask = 0xfff;
    while (node) {
        Tuple *use = node->use;
        unsigned short size = t->type.bits & mask;
        unsigned short useSize = use->type.bits & mask;
        if (useSize > size)
            return 1;
        node = node->next;
    }
    return 0;
}
