// When reordering is enabled, build a temporary list by appending
// symbols outside the special set, then inserting members of the set.
#include "stacklocals.h"

struct tagFUNC;
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
struct _tag_NSYMLIST {
    int count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned flags;
};
struct StackModule {
    char pad_0[0x398];
    unsigned flags;
};
struct StackState {
    char pad_0[0x850];
    StackModule *module;
    char pad_854[0xb950 - 0x854];
    int reorder;
    char pad_b954[8];
    _tag_NSYMLIST reserved;
};
extern __declspec(thread) StackState tls_0;
int Contains(_tag_NSYMLIST *, tagSYMBOL *);
void InsertSymbol(_tag_NSYMLIST *, tagSYMBOL *);
void InsertSymbolTail(_tag_NSYMLIST *, tagSYMBOL *);

class StackPack {
    tagSYMLIST *automatics;
    void AllocateAutomatics(tagFUNC *);
    void StkAllocateAutomatic(tagSYMBOL *);
};

// @ 0x1017c6f0 open 89% regalloc: dropping the allocation receiver and aligning the frame still reloads edx after Contains
void StackPack::AllocateAutomatics(tagFUNC *)
{
    tagSYMLIST *list = automatics;
    _tag_NSYMLIST ordered;
    if ((tls_0.module->flags & 0x78000000) && tls_0.reorder) {
        ordered.count = 0;
        ordered.head = 0;
        ordered.tail = 0;
        ordered.flags = 0;
        for (; list; list = list->next)
            if (!Contains(&tls_0.reserved, list->symbol))
                InsertSymbolTail(&ordered, list->symbol);
        for (list = tls_0.reserved.head; list; list = list->next)
            InsertSymbol(&ordered, list->symbol);
        list = ordered.head;
    }
    for (; list; list = list->next)
        if (!(list->symbol->flags & 0x800))
            StkAllocateAutomatic(list->symbol);
}
