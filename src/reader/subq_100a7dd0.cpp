// Pushes the address of an SSR as a leaf and extracts the parts of it the
// reader needs (reader.obj).
#include "reader.h"

struct tagSSR {
    char field_0[0x14];
    signed char field_14;   // 0x14
    char field_15[0x23];
    unsigned char cls;      // 0x34
    unsigned flags;         // 0x38
    char field_3c[0x10];
    tagSSR *field_4c;      // 0x4c
    unsigned field_50;      // 0x50
    unsigned flags50;       // 0x54
};

struct tagNODE {
    char field_0[0x20];
    unsigned op;            // 0x20
    char field_24[4];
    tagSSR *ssr;            // 0x28
};

struct tagFUNC {
    char field_0[8];
    void *entry;            // 0x8
};

extern int FWvmMapSsrEntrys;
extern int WvmUnsupportedCode;
extern int Wvm_flag;
extern int ClrCallIL;
extern int tls_index;

tagSSR *WvmMdMapSsrEntry(tagSSR *, tagFUNC *);
Tuple *TupMakeUserAddr(tagSSR *);
void RdrExtract(tagTUPSTACK *, unsigned, int, int, int);
void RdrTLSAccess(tagTUPSTACK *);

// @ 0x100a7dd0 open 23% partial: SSR class-4/1 paths, leaf push and the RdrExtract calls; the WVM mapping and the remaining reader paths are not reconstructed
void __fastcall RdrOpName(tagTUPSTACK **stk, tagNODE *n, tagFUNC *f)
{
    tagSSR *s = n->ssr;
    Tuple *leaf;
    int cls;

    if (s->cls == 4) {
        if (FWvmMapSsrEntrys == 0 || (s->field_4c != 0 && s->field_4c->field_14 >= 0 && s->field_4c->field_14 <= 5)) {
            if (s->field_4c != 0 && s->field_4c->field_14 >= 0 && s->field_4c->field_14 <= 5)
                WvmUnsupportedCode |= 0x800;
            if (s->flags & 0x20000000)
                WvmUnsupportedCode |= 0x10000;
            if ((s->field_50 & 0x4000) && (s->flags50 & 0x20000))
                WvmUnsupportedCode |= 0x1000;
        } else {
            n->ssr = WvmMdMapSsrEntry(s, f);
        }
    }
    leaf = TupMakeUserAddr(n->ssr);
    RdrTupStackPush(stk, leaf);
    cls = n->ssr->cls;
    if ((cls == 1 || cls == 4) && (*(unsigned *)((char *)n->ssr + 0x37) & 0x400))
        RdrExtract(*stk, 0, 0, 0, 0xff);
    if (Wvm_flag != 0 && n->ssr->cls == 1 && (n->ssr->flags & 8))
        RdrExtract(*stk, 0, 0, 0, 0xff);
    if (n->ssr->cls == 1 && (n->ssr->flags & 0x1000))
        RdrTLSAccess(*stk);
}


