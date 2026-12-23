// @ 0x10182ef0 open 95%
// sehgenw.obj: close the fault try of `state` before `where`; returns the
// parent state.  Ported from the 2005 source (c2/sehgenw.c) onto the 2012
// helpers the original calls.
#include "tuple.h"

struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;      // +8
    char field_c[0x3c];
    int lineBase;           // +0x48
};

struct EHINFO {
    char field_0[0x10];
    unsigned kindFlags;     // +0x10
    char field_14[4];
    int parentState;        // +0x18
    char field_1c[0x18];
    tagFUNC *funclet;       // +0x34
};

struct tagTRY {
    char field_0[4];
    tagTRY *next;           // +4
};

// The thread state this file reads, at the offsets the code uses (tls_0 is
// offset 0 of the thread's block).
struct ThreadBlock {
    char field_0[0xdcb0];
    int absLine;                    // +0xdcb0
    char field_dcb4[8];
    int line;                       // +0xdcbc
    char field_dcc0[0xc];
    tagFUNC *function;              // +0xdccc
    char field_dcd0[0x12994 - 0xdcd0];
    int *tryOpen;                   // +0x12994
    char field_12998[4];
    tagTRY *curTry;                 // +0x1299c
};
__declspec(thread) ThreadBlock tls_0;

EHINFO *__fastcall get_ehinfo(int);
void __fastcall WvmPopTryNest(tagTRY *);
Tuple *__fastcall WvmEhMakeFault(tagFUNC *, Tuple *);
void __fastcall WvmEhSetDtorFlag(EHINFO *, int, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
int __fastcall WvmTCState();

int __fastcall WvmEhCloseState(int state, Tuple *where)
{
    EHINFO *e = get_ehinfo(state);
    if (e->funclet == 0 || (e->kindFlags & 0x400))
        return e->parentState;
    Tuple *p = Tuple::FindPrevLabelOrInstr(where);
    if (p->kind != 0x1a) {
        tls_0.line = p->line;
        if (p->line)
            tls_0.absLine = tls_0.function->lineBase + p->line;
    }
    if (e->kindFlags & 0x2000) {
        int top = WvmTCState();
        if (e->parentState < top) {
            WvmEhSetDtorFlag(e, 1, Tuple::InsertAfter, p);
            return e->parentState;
        }
    }
    WvmPopTryNest(tls_0.curTry->next);
    Tuple *f = WvmEhMakeFault(e->funclet, (Tuple *)tls_0.curTry->next);
    Tuple::InsertAfter(p, f);
    tls_0.tryOpen[state] = 0;
    return e->parentState;
}
