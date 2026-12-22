// build: ltcg
// When reordering is enabled, build a temporary list by appending
// symbols outside the special set, then inserting members of the set.
#include "stacklocals.h"

struct tagFUNC;
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
};
struct StackModule {
    char pad_0[0x398];
    unsigned flags;
};
struct StackState {
    char pad_30[0x850 - 0x30];
    StackModule *module;
    char pad_854[0xb950 - 0x854];
    int reorder;
    char pad_b954[8];
    _tag_NSYMLIST reserved;
};
extern __declspec(thread) StackState tls_30;
// The real body (bgi/lists.cpp, 0x101c6810). The link sees that it leaves edx, the symbol, alone.
__declspec(noinline) int Contains(_tag_NSYMLIST *list, tagSYMBOL *sym)
{
    for (tagSYMLIST *p = list->head; p; p = p->next)
        if (p->sym == sym)
            return 1;
    return 0;
}
void InsertSymbol(_tag_NSYMLIST *, tagSYMBOL *);
void InsertSymbolTail(_tag_NSYMLIST *, tagSYMBOL *);

class StackPack {
    tagSYMLIST *automatics;
    void AllocateAutomatics(tagFUNC *);
    void StkAllocateAutomatic(tagSYMBOL *);
};

// @ 0x1017c6f0 forced 0,14,11,12,13,15/1,2,3,4,5,6,7,8,9,10; frame align on; conv ?StkAllocateAutomatic@StackPack@@AAEXPAUtagSYMBOL@@@Z dead=0
void StackPack::AllocateAutomatics(tagFUNC *)
{
    tagSYMLIST *list = automatics;
    _tag_NSYMLIST ordered;
    if ((tls_30.module->flags & 0x78000000) && tls_30.reorder) {
        ordered.count = 0;
        ordered.head = 0;
        ordered.tail = 0;
        ordered.pool = 0;
        for (; list; list = list->next)
            if (!Contains(&tls_30.reserved, list->sym))
                InsertSymbolTail(&ordered, list->sym);
        for (list = tls_30.reserved.head; list; list = list->next)
            InsertSymbol(&ordered, list->sym);
        list = ordered.head;
    }
    for (; list; list = list->next)
        if (!(list->sym->flags & 0x800))
            StkAllocateAutomatic(list->sym);
}
