// Restore the scheduled function's prologue and epilogue.
#include "tuple.h"
struct FuncNode {
    char pad_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct FuncLists { FuncNode *head, *tail; };
struct tagFUNC {
    char pad_0[8];
    FuncLists *lists;
    char pad_c[0x50];
    unsigned char flags;
};

struct Scheduler {
    char pad_0[0x1073c];
    int skip;
    char pad_10740[0x11c54 - 0x10740];
    Tuple *proAnchor, *epiAnchor;
    Tuple *saved[20];
    int count;
};
extern __declspec(thread) Scheduler tls_0;
extern unsigned short g_100420a8[];
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x10196210 open 90% regalloc: the TLS base stays in edi instead of esi and the prologue count differs across Tuple::Unlink
void SchmdRestoreProEpi(tagFUNC *func)
{
    int steps = 0;
    if (tls_0.skip == 1 || (func->flags & 1))
        return;
    Tuple *first = func->lists->head->first;
    Tuple *pro = first->next;
    while (pro->opcode != 0x595)
        pro = pro->next;
    // The distance test restarts from the head after locating the prologue.
    for (Tuple *p = *(Tuple *volatile *)&first->next; p != tls_0.proAnchor; p = p->next)
        ++steps;
    if (steps < 30 || tls_0.count <= 0) {
        Tuple::Unlink(pro);
        Tuple::InsertAfter(tls_0.proAnchor, pro);
    } else {
        if (tls_0.proAnchor != tls_0.saved[0])
            assert(g_100420a8, 0x1e7);
        Tuple *anchor = pro->prev;
        for (int i = 0; i < tls_0.count; ++i) {
            Tuple::Unlink(tls_0.saved[i]);
            Tuple::InsertAfter(anchor, tls_0.saved[i]);
        }
    }
    if (!tls_0.epiAnchor)
        return;
    Tuple *epi = func->lists->tail->last->prev;
    while (epi && epi->opcode != 0x597)
        epi = epi->prev;
    Tuple::Unlink(epi);
    Tuple *p = func->lists->head->first->next;
    while (p->opcode != 0x595) {
        if (p == tls_0.epiAnchor) {
            while (p->opcode != 0x595)
                p = p->next;
            Tuple::InsertAfter(p, epi);
            return;
        }
        p = p->next;
    }
    Tuple::InsertBefore(tls_0.epiAnchor, epi);
}
