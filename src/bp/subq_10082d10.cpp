#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;
    char field_24[0x94];
    unsigned long number;
};
struct tagBV;
extern __declspec(thread) tagBV **tls_b9c0;
unsigned char FbvTestBit(tagBV *, unsigned long);
int BpIsRareCall(Tuple *);

// @ 0x10082d10 open 93% layout: the profile moved the two loop exits and the shared tail blocks; the instruction multiset is not equal (a block of the r1/r2 tail differs), so the layout forcing refuses it
// Rare-call heuristic: a successor whose first call is to a function unlikely to return
// (and does not post-dominate) is taken to be the unlikely one.
int BpRareCallHeuristic(tagBLOCK *b, tagBLOCK *s1, tagBLOCK *s2)
{
    Tuple *t;
    int r1 = 0, r2 = 0;
    for (t = s2->first->next; t != s2->last; t = t->next) {
        if (t->kind == 0xe && BpIsRareCall(t)) {
            r1 = t->kind == 0xe && !FbvTestBit(tls_b9c0[b->number], s2->number);
            break;
        }
    }
    for (t = s1->first->next; t != s1->last; t = t->next) {
        if (t->kind == 0xe && BpIsRareCall(t)) {
            r2 = t->kind == 0xe && !FbvTestBit(tls_b9c0[b->number], s1->number);
            break;
        }
    }
    if (r1) {
        if (!r2)
            return 1;
    } else if (r2)
        return 0;
    return -1;
}
