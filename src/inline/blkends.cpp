// Moving block-end tuples into the SDU tree while walking a tuple chain.
#include "fleet/tuple_s012.h"
#include "accessors.h"

CHECKED_READ(next)

extern Tuple *__fastcall SduTreeRoot(Tuple *t);

struct TlsState {
    char pad_0[0xddf4];
    int field_ddf4;
};
extern __declspec(thread) TlsState tls_0;

// @ 0x100b8a10 forced 0,1,2,5,7,6,3,4; counts entry=1000 bi@9.0=0:0:0 fill; speed off
void __fastcall MoveBlkends(Tuple *t, Tuple *list, tagFUNC *func)
{
    (void)func;
    char *base = (char *)&tls_0;
    base += 8;
    if (*(int *)(base + 0xdcec)) {
        Tuple *root = SduTreeRoot(list);
        Tuple *p = t;
        while (p->opcode != 0x593) {
            Tuple *next = Read_next(p);
            if (p->opcode == 0x599) {
                Tuple::Unlink(p);
                p->next = Read_next(root);
                root->next = p;
                p->prev = root;
                Read_next(p)->prev = p;
                root = p;
            }
            p = next;
        }
    }
}
