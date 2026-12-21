// Drop a tuple from the pending-removal list, then remove it from the instruction stream.
#include "tuple.h"
struct tagGOPTLIST { tagGOPTLIST *next; Tuple *node; };
extern __declspec(thread) tagGOPTLIST *tls_de44;
tagGOPTLIST *GoptListRemove(tagGOPTLIST *, void *);

// @ 0x10156ee0 forced 0,2/1; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; shrinkwrap off
void GoptRemove(Tuple *t)
{
    if (tls_de44)
        tls_de44 = GoptListRemove(tls_de44, t);
    Tuple::Remove(t, 0);
}
