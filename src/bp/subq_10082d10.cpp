// bp.obj: rare-call heuristic. The successor that holds a call to a function
// unlikely to return normally (and does not post-dominate) is unlikely.
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;     // 0x1c, 0x20
    char field_24[0x94];
    unsigned long number;   // 0xb8
};
extern __declspec(thread) tagBV **tls_b9c0;
unsigned char FbvTestBit(tagBV *, unsigned long);
int __fastcall BpIsRareCall(Tuple *call);

enum { TK_CALL = 0xe };

// @ 0x10082d10 open 93%
int __fastcall BpRareCallHeuristic(tagBLOCK *b, tagBLOCK *s1, tagBLOCK *s2)
{
    int r1 = 0, r2 = 0;
    Tuple *t;

    for (t = s2->first->next; t != s2->last; t = t->next) {
        if (t->kind == TK_CALL && BpIsRareCall(t)) {
            if (t->kind == TK_CALL && !FbvTestBit(tls_b9c0[b->number], s2->number))
                r1 = 1;
            else
                r1 = 0;
            break;
        }
    }
    for (t = s1->first->next; t != s1->last; t = t->next) {
        if (t->kind == TK_CALL && BpIsRareCall(t)) {
            if (t->kind == TK_CALL && !FbvTestBit(tls_b9c0[b->number], s1->number))
                r2 = 1;
            else
                r2 = 0;
            break;
        }
    }
    if (r1) {
        if (!r2)
            return 1;
    } else if (r2) {
        return 0;
    }
    return -1;
}
