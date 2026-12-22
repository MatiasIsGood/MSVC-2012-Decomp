// build: ltcg
// Adding a tuple to the loop optimiser's delete list, once.
class Tuple;

struct tagGOPTLIST {
    tagGOPTLIST *next;                      // 0
    Tuple *node;                            // 4
};

// In this standalone LTCG link the thread state starts at +0x10.
struct LoptTls {
    char pad_10[0xddc8 - 0x10];
    tagGOPTLIST *deleteList;                // 0xddc8, the tuples to delete
};
extern __declspec(thread) LoptTls tls_10;

tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);

// Its body stands in globopt/cse.cpp. It is here because the linked caller keeps the tuple in edx over the call.
__declspec(noinline) unsigned char __fastcall GoptIsOnList(tagGOPTLIST *list, Tuple *node)
{
    for (; list; list = list->next)
        if (list->node == node)
            return 1;
    return 0;
}

// @ 0x10160be0 forced 0,2,3,1
unsigned char __fastcall LoptAddDeleteList(Tuple *t)
{
    if (GoptIsOnList(tls_10.deleteList, t))
        return 0;
    tls_10.deleteList = GoptListPush(tls_10.deleteList, t);
    return 1;
}
