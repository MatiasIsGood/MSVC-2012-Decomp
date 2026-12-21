// The global optimiser's pooled list of (tuple, node) pairs.
struct tagGOPTLIST {
    tagGOPTLIST *next;
    void *node;
};

extern __declspec(thread) tagGOPTLIST *tls_de70;         // the free list of pooled nodes

void __fastcall GoptListAlloc();
char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x10161970 exact
void __fastcall GoptListAlloc()
{
    tagGOPTLIST *block = (tagGOPTLIST *)getmem(6, 0xff8);
    tls_de70 = block;
    tagGOPTLIST *p = block;
    tagGOPTLIST *end = (tagGOPTLIST *)((char *)block + 0xfe0);
    while (p < end) {
        p->next = (tagGOPTLIST *)((char *)p + 0x10);
        p = p->next;
    }
    p->next = 0;
}

// @ 0x1015f420 forced 0,1,3,2; reg t134 ecx; reg list esi
tagGOPTLIST *__fastcall GoptListPop(tagGOPTLIST *list, void **item)
{
    if (list) {
        void *node = list->node;
        tagGOPTLIST *rest = list->next;
        *item = node;
        _ReadWriteBarrier(); // Release the output register before loading the TLS free list.
        list->next = tls_de70;
        tls_de70 = list;
        return rest;
    }
    *item = 0;
    return 0;
}

// @ 0x1010e160 exact
void __fastcall GoptListFree(tagGOPTLIST **list)
{
    tagGOPTLIST *last = *list;
    if (!last)
        return;
    for (; last->next; last = last->next) {
    }
    last->next = tls_de70;
    tls_de70 = *list;
    *list = 0;
}

// @ 0x10160f90 forced 0,2,1
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item)
{
    if (!tls_de70)
        GoptListAlloc();
    tagGOPTLIST *node = tls_de70;
    tls_de70 = node->next;
    node->next = list;
    node->node = item;
    return node;
}
