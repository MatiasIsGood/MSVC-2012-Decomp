// Getting (or creating) the symbol a dereference refers to.
#include "internal.h"

struct DerefSym {
    char pad[0xc];
    DerefSym *next;                             // +0xc
    DerefSym *chain;                            // +0x10
    char pad2[0x14];
    int field_28;                               // +0x28
    tagSYM *owner;                              // +0x2c
};

tagSYM *__fastcall NewDerefSym();

// @ 0x101a25f0 forced 0,1,2,5,3,7,4/6
tagSYM *__fastcall GetDerefSym(tagSYM *sym, long)
{
    DerefSym *head = (DerefSym *)sym->field_38;
    DerefSym *prev = 0;
    if (!head->next) {
        DerefSym *first = (DerefSym *)NewDerefSym();
        first->field_28 = -1;
        first->next = first;
        first->owner = sym;
        head->next = first;
        DerefSym *second = (DerefSym *)NewDerefSym();
        second->next = head->next;
        second->owner = sym;
        head->next->chain = second;
    }
    for (DerefSym *cur = head->next; cur; cur = cur->chain) {
        if (cur->field_28 == -1)
            return (tagSYM *)cur;
        prev = cur;
    }
    DerefSym *entry = (DerefSym *)NewDerefSym();
    DerefSym *root = head->next;
    entry->field_28 = -1;
    entry->next = root;
    entry->owner = sym;
    prev->chain = entry;
    return (tagSYM *)entry;
}
