// Adding a tuple to the loop optimiser's delete list, once.
// @ 0x10160be0 open 95% schedule: the original keeps the node in edx across the call to GoptIsOnList and places the zero-return block in the cold area

struct tagGOPTLIST;
class Tuple;

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);

unsigned char __fastcall GoptIsOnList(tagGOPTLIST *list, Tuple *node);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);

unsigned char __fastcall LoptAddDeleteList(Tuple *t)
{
    tagGOPTLIST *block = ((tagGOPTLIST **)__readfsdword(0x2c))[tls_index];
    tagGOPTLIST *list = *(tagGOPTLIST **)((char *)block + 0xddc8);
    unsigned char on = GoptIsOnList(list, t);
    if (!on) {
        *(tagGOPTLIST **)((char *)block + 0xddc8) = GoptListPush(list, t);
        return 1;
    }
    return 0;
}
