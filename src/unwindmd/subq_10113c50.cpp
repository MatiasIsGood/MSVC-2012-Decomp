// build: ltcg
// Build the unwind info of a function (unwindmd.obj).
#include "unwind.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;        // 0x08
    char field_9[3];
    char field_c[0x14];
    unsigned field_20;         // 0x20
    char field_24[0x13];
    unsigned short field_37;   // 0x37
    Tuple *field_39;           // 0x39
};

struct tagBLOCK_;
struct tagFLOWGRAPH_ {
    tagBLOCK_ *first;
};
struct tagBLOCK_ {
    char field_0[0x1c];
    Tuple *first;
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH_ *graph;      // 0x08
    char field_c[0x20];
    tagWRAPRGN *field_2c;      // 0x2c
    char field_30[0x8c];
    tagWRAPRGN field_bc;       // 0xbc
};

struct ThreadState {
    char field_0[0xdccc];
    tagFUNC *field_dccc;       // 0xdccc: the function being emitted
    char field_dcd0[0x119f0 - 0xdcd0];
    void *field_119f0;         // 0x119f0: array of 0x14-byte records
    int field_119f4;           // 0x119f4: count
    tagSEGDSCR *field_119f8;    // 0x119f8
    char field_119fc[0x11bfc - 0x119fc];
    int field_11bfc;           // 0x11bfc
    char field_11c00[0x123f4 - 0x11c00];
    int field_123f4;           // 0x123f4
};
extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

unsigned char __fastcall RgnMdFindChildFlags(tagWRAPRGN *, tagWRAPRGN *, unsigned char);
void __fastcall RgnMdDetermineEHType(tagFUNC *, tagWRAPRGN **, int *, unsigned char);
void __fastcall RgnMdFindSEHBoundaries(tagFUNC *);
tagWRAPRGN *__fastcall RgnMdCreateStaticAliasLabel(tagWRAPRGN *, tagFUNC *);
int __fastcall UWBuildUnwindCodes(tagFUNC *, tagWRAPRGN *, tagSEGDSCR *, Tuple *);

// @ 0x10113c50 open 35% other: 2012-only unwind-info builder; segment scan, wrapper/region setup and unwind-code wiring only partially reconstructed from the listing
void __fastcall UWBuildUnwindInfo(tagFUNC *func)
{
    ThreadState *tls = (ThreadState *)((void **)__readfsdword(0x2c))[tls_index];
    tagFUNC *saved = tls->field_dccc;
    tls->field_dccc = func;

    unsigned char childFlags = RgnMdFindChildFlags(func->field_2c, &func->field_bc, 0);
    int eh = 0;
    tagWRAPRGN *type = 0;
    RgnMdDetermineEHType(func, &type, &eh, childFlags);
    if (eh != 0) {
        RgnMdFindSEHBoundaries(func);
        tls->field_dccc = saved;
        return;
    }
    int extra = type != 0 ? 2 : 0;
    Tuple *first = func->graph->first->first;
    int count = 0;
    for (int i = 0; i < tls->field_119f4; i++) {
        if (tls->field_119f8[i].primary == (SegmentSymbol **)func)
            break;
        count++;
    }

    tagWRAPLST *node = (tagWRAPLST *)getmem(0, 8);
    node->next = 0;
    tagWRAPRGN *wrap = (tagWRAPRGN *)getmem(0, 0x5c);
    node->region = wrap;

    wrap->field_2c = (wrap->field_2c & 7) | (childFlags << 3);
    wrap->field_2f[3] = 0;
    *(int *)((char *)wrap + 0x50) = extra;
    *(int *)((char *)wrap + 0x54) = 0;
    unsigned char bit = (unsigned char)(extra + extra) ^ wrap->flags;
    wrap->flags ^= bit & 2;
    int rc = UWBuildUnwindCodes(func, wrap, tls->field_119f8, first);
    if (*(int *)((char *)wrap + 0x50) == 0 && wrap->slots != 0)
        ;
    else if (func->field_bc.field_18 != 0)
        ;
    tls->field_dccc = saved;
    (void)rc;
}
