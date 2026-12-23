// @ 0x1017e0e0 open 93%
// New entry block of a remainder region: split the entry block, collect the
// bit vectors of the arcs coming from the cut, and add the arc to the entry.
#include "tuple.h"

enum tagMEMPOOL { InnerLoopPool = 9 };

struct tagBV {
    void *nodes;                    // +0
    unsigned char pool;             // +4
};
struct tagBLOCK;
struct tagARC {
    tagARC *nextOutgoing;           // +0
    tagARC *nextIncoming;           // +4
    tagBLOCK *source;               // +8
    tagBLOCK *sink;                 // +0xc
};
struct tagBLOCK {
    tagBLOCK *next;                 // +0
    tagBLOCK *prev;                 // +4
    tagARC *incoming;               // +8
    tagARC *outgoing;               // +0xc
    char field_10[8];               // +0x10
    unsigned flags;                 // +0x18
    Tuple *first;                   // +0x1c
    Tuple *end;                     // +0x20
    char field_24[0x18];            // +0x24
    tagBV *field_3c;                // +0x3c
    tagBV *field_40;                // +0x40
    tagBV *field_44;                // +0x44
    tagBV *field_48;                // +0x48
};
struct tagFUNC {
    char field_0[0x48];
    int baseLine;                   // +0x48
};
struct tagBLOCKLIST {
    tagBLOCK *block;                // +0
};
// The thread's state at TLS offset 8 (docs/codegen.md, Thread-local state).
struct InlineState {
    char field_0[0xdca8];
    int field_dca8;                 // +0xdca8: line number (TLS 0xdcb0)
    char field_dcac[8];
    int field_dcb4;                 // +0xdcb4: line offset (TLS 0xdcbc)
};
extern __declspec(thread) InlineState tls_8;

tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
tagBV *__fastcall SbvCreateFrom(tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvAnd(tagBV *, tagBV *);
void __fastcall SbvFree(tagBV *);
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
void __fastcall PtInlRedirect(tagFUNC *, tagARC *, tagBLOCK *);

tagBLOCK *__fastcall PtInlNewEntryBlock(tagFUNC *func, tagBLOCKLIST *list)
{
    tagBLOCK *ent = list->block;
    tagBLOCK *nb;
    tagBV *tmp;
    tagARC *nx;

    tls_8.field_dcb4 = ent->first->line;
    if (ent->first->line != 0)
        tls_8.field_dca8 = func->baseLine + ent->first->line;
    nb = FgSplitBlock(func, ent->prev, ent->first);
    nb->field_48 = SbvCreateFrom(ent->field_48);
    SbvOr(nb->field_48, ent->field_40);
    tmp = BvAllocPbv(InnerLoopPool);
    tmp->pool = InnerLoopPool;
    for (tagARC *e = ent->incoming; e != 0; e = nx) {
        nx = e->nextIncoming;
        tagBLOCK *src = e->source;
        if ((src->flags & 1) != 0) {
            PtInlRedirect(func, e, nb);
            SbvOr(tmp, src->field_3c);
            SbvOr(tmp, src->field_44);
        }
    }
    SbvAnd(nb->field_48, tmp);
    SbvFree(tmp);
    FgAddArc(func, nb, ent);
    return nb;
}
