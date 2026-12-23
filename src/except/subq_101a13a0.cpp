// @ 0x101a13a0 open 3% partial: only the prologue, the end/first-tuple setup, the early return and the line tracking of the tuple loop are reconstructed; the 2012 process_SEH reworks the 2005 one with many different helpers (RdrTopStackDst, SymMakeTmpReg, RegTuple/CallTuple construction), and the 1281-byte cold area is not attempted.
// except.obj: process the SEH tuples of a function after reading.
#include "tuple.h"

struct tagGRAPHBLOCK {
    char field_0[0x1c];
    Tuple *marker;            // 0x1c
};

struct tagGRAPH {
    tagGRAPHBLOCK *first;     // 0x00
    char *field_4;            // 0x04
};

struct tagFUNC {
    tagSYMBOL *symbol;        // 0x00
    void *field_4;
    tagGRAPH *graph;          // 0x08
    char field_c[0x3c];
    int field_48;             // 0x48
};

extern __declspec(thread) char tls_0[];

void __fastcall process_SEH(tagFUNC *f)
{
    char *thread = tls_0;
    tagGRAPH *g = f->graph;
    Tuple *end = *(Tuple **)(g->field_4 + 0x20);
    Tuple *t = (*(tagGRAPHBLOCK **)g)->marker->next;

    if (t == end)
        return;
    do {
        Tuple *nextT = t->next;
        unsigned line = t->line;
        *(int *)(thread + 0xdcbc) = line;
        if (line != 0)
            *(int *)(thread + 0xdcb0) = line + f->field_48;
        switch (t->kind) {
        default:
            break;
        }
        t = nextT;
    } while (t != end);
}
