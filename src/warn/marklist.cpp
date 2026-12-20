#include "analysis_types.h"
struct tagTUPLELIST {
    Tuple *tup;
    tagTUPLELIST *next;
};

// @ 0x100bb820 forced 0,17,1/2,3,4,5,6,7,8,9,10,11,12,14,13,15,16; speed off
int WrnUpdateMarklist(tagTUPLELIST **head, Tuple *old, Tuple *replacement)
{
    int changed = 0;
    tagTUPLELIST *prev = 0;
    for (tagTUPLELIST *mark = *head; mark; prev = mark, mark = mark->next) {
        Tuple *t = mark->tup;
        for (tagTUPLELIST *use = (tagTUPLELIST *)t->field_3c; use; use = use->next) {
            if (use->tup != old)
                continue;
            Tuple *next = replacement ? replacement : old->next;
            changed |= 1;
            if (!next) {
                t->field_3c = -1;
                if (prev)
                    prev->next = mark->next;
                else
                    *head = mark->next;
                break;
            }
            use->tup = next;
        }
    }
    return changed;
}
