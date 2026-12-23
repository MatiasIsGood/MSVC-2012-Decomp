// @ 0x10182ef0 open 85% regalloc: frame differs (original spills state to [ebp-4] and pushes esi/edi, then ebx in the block); register allocation of the 2005 reference body 85%
// WvmEhCloseState from sehgenw.obj (also in the 2005 compiler, sehgenw.c 10c8cb50): close the
// fault tries that are left at this state and return the parent state.
#include "tuple.h"

struct _eh_info {
    char field_0[0x10];
    unsigned kindFlags;                         // 0x10
    char field_14[4];
    int parentState;                            // 0x18
    char field_1c[0x18];
    void *tryDtor;                              // 0x34
};

_eh_info *get_ehinfo(int state);
int WvmTCState();
void __fastcall WvmPopTryNest(int, Tuple *);
Tuple *__fastcall WvmEhMakeFault(int, Tuple *, Tuple *);
void __fastcall WvmEhSetDtorFlag(_eh_info *, int, void (__fastcall *)(Tuple *, Tuple *), Tuple *);

extern __declspec(thread) char tls_0[];

int __fastcall WvmEhCloseState(int state, Tuple *where)
{
    _eh_info *e = get_ehinfo(state);
    void *d = e->tryDtor;

    if (d != 0 && !(e->kindFlags & 0x400)) {
        Tuple *p = Tuple::FindPrevLabelOrInstr(where);

        while (p->kind == 0x1a)                  // skip labels
            p = Tuple::FindPrevLabelOrInstr(p);
        {
            int *lineOffset = (int *)(tls_0 + 0xdcbc);
            int *lineNumber = (int *)(tls_0 + 0xdcb0);

            *lineOffset = p->line;
            if (p->line)
                *lineNumber = *(int *)(*(char **)(tls_0 + 0xdccc) + 0x48) + p->line;
        }
        if (e->kindFlags & 0x2000) {
            int top = WvmTCState();
            if (e->parentState < top) {
                WvmEhSetDtorFlag(e, 1, Tuple::InsertAfter, p);
                return (e->parentState);
            }
        }
        {
            Tuple **curTry = (Tuple **)(tls_0 + 0x1299c);
            Tuple *f;

            WvmPopTryNest(0, (*curTry)->next);
            f = WvmEhMakeFault(0, *curTry, (Tuple *)d);
            f->next = p->next;
            p->next = f;
            f->prev = p;
            f->next->prev = f;
            ((int *)(tls_0 + 0x12994))[state] = 0;
        }
    }
    return (e->parentState);
}
