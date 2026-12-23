// @ 0x10047490 open 66% regalloc: the original keeps f in esi and last in a frame slot while ours swaps esi/edi and re-promotes values; the TLS block is read once into ecx there. The descriptor/init record machinery (newnametabwithname, new_init, put_init, InitCreateSymbolicSubrec) is reconstructed from the listing only, several fields are guesses.
// gz.obj: emit the frame-descriptor table of a function before its exit tuple.
#include "tuple.h"

struct tagSYMBOL {
    char field_0[4];
    char *name;                 // 0x04
    char field_8[0x20];
    unsigned long index;        // 0x28
    char field_2c[0xa];
    unsigned char field_36;     // 0x36
};

struct RTCFRAMEDESC {
    tagSYMBOL *ssr;             // 0x00
    Tuple *label;               // 0x04
    int isAlloca;               // 0x08
    RTCFRAMEDESC *next;         // 0x0c
};

struct tagBV;

struct tagFUNC {
    tagSYMBOL *symbol;          // 0x00
    char field_4[0x70];
    int field_74;               // 0x74
    char field_78[0x2c];
    int field_a4;               // 0xa4
    char field_a8[0x3c];
    unsigned field_e4;          // 0xe4
    unsigned field_e8;          // 0xe8
    char field_ec[0xf618];
    int field_f704;             // 0xf704
};

struct InitRecord {
    char field_0[4];
    InitRecord *field_4;        // 0x04
    int field_8;                // 0x08
    unsigned short field_c;     // 0x0c
    int field_e;                // 0x0e
    int field_10;               // 0x10
    int field_12;               // 0x12
    char field_16[4];
    unsigned char field_1a;     // 0x1a
};

extern __declspec(thread) RTCFRAMEDESC *tls_e0c4;
extern __declspec(thread) tagBV *tls_e0ac;
extern __declspec(thread) int tls_e0ec;
extern __declspec(thread) int tls_113f4;

extern unsigned char DeferSymbolEmission;
extern tagSYMBOL *Symtab0;
extern char *g_100167d8;
extern char *g_10016854;
extern char *g_10016860;

char *getmem(unsigned pool, unsigned size);
int sprintf_s(char *buf, unsigned size, const char *fmt, ...);
void *newnametabwithname(int, tagSYMBOL *, int, int, int, int, int, int, int, int, int);
tagSYMBOL *SsrSegmap(tagSYMBOL *, int);
void AssociateInitSymbol(tagSYMBOL *);
InitRecord *new_init(int);
void put_init(InitRecord *, void *);
void *InitCreateSymbolicSubrec(tagSYMBOL *, void *, int, int);
void to_be_emitted(tagSYMBOL *, int);
tagSYMBOL *putsym(tagSYMBOL *, tagSYMBOL *);
void RtcMDCheckStackVars(tagFUNC *, tagSYMBOL *);
int MdmGetRBPLocalOffset();

static char *NameLength(const char *name, unsigned extra)
{
    const char *end = name + 1;
    while (*name++)
        ;
    return (char *)(name - end + extra);
}

Tuple *__fastcall RtcEmitFrameDescriptor(tagFUNC *f, Tuple *last)
{
    int count = 0;

    if (f->field_e4 & 0x80000)
        return last;
    RTCFRAMEDESC *d = tls_e0c4;
    for (; d; d = d->next)
        if (d->isAlloca)
            count++;
    if (count == 0 && tls_e0ec == 0)
        return last;
    void *nametab;
    if (f->field_e8 & 0x4000000) {
        if (f->field_74 != tls_113f4 + 0x258)
            MdmGetRBPLocalOffset();
        nametab = (void *)f->field_f704;
    } else {
        nametab = (void *)f->field_f704;
    }

    tagSYMBOL *sect = (tagSYMBOL *)last;
    int align = DeferSymbolEmission ? 4 : 0;

    // Name of the frame descriptor section.
    if (DeferSymbolEmission) {
        nametab = newnametabwithname(0, Symtab0, 6, count << 6, 4, align, 4, 0x80, 0, 0, 0);
    } else {
        nametab = (void *)f->field_f704;
    }
    unsigned len = (unsigned)NameLength(f->symbol->name, 0xc);
    char *buf = getmem(4, len);
    sprintf_s(buf, len, g_100167d8, f->symbol->name, g_10016854);
    sect->name = buf;
    sect->field_0[0xc] = 0;
    SsrSegmap(sect, 0);
    AssociateInitSymbol(sect);
    InitRecord *init = new_init(0);
    init->field_10 = sect->index;
    InitRecord **slot = &init->field_4;

    for (d = tls_e0c4; d; d = d->next) {
        if (d->isAlloca == 0)
            continue;
        tagSYMBOL *ssr = d->ssr;
        int off = ssr->index;
        int size = ssr->field_0[0];      // guess: descriptor size
        InitRecord *r = new_init(1);
        *slot = r;
        r->field_1a = 1;
        r->field_c = 4;
        r->field_8 = 2;
        r->field_e = (int)slot + off;
        r->field_12 = 0;
        InitRecord *r2 = new_init(1);
        r->field_4 = r2;                 // guess
        r2->field_1a = 1;
        r2->field_c = 4;
        r2->field_8 = 2;
        r2->field_e = (int)slot;
        r2->field_12 = 0;
        InitCreateSymbolicSubrec(ssr, (void *)slot, 8, 0);
        slot = &r2->field_4;              // guess
    }

    put_init(init, nametab);
    to_be_emitted(sect, (sect->field_36 >> 5) & 1);
    tagSYMBOL *sym = putsym(Symtab0, sect);
    if (DeferSymbolEmission) {
        nametab = newnametabwithname(0, Symtab0, 6, 0x10, 4, align, 4, 0x80, 0, 0, 0);
    } else {
        nametab = (void *)f->field_f704;
    }
    len = (unsigned)NameLength(f->symbol->name, 0xe);
    buf = getmem(4, len);
    sprintf_s(buf, len, g_100167d8, f->symbol->name, g_10016860);
    sect->name = buf;
    sect->field_0[0xc] = 0;
    SsrSegmap(sect, 0);
    AssociateInitSymbol(sect);
    init = new_init(0);
    init->field_10 = sect->index;
    InitRecord *r = new_init(1);
    init->field_4 = r;
    r->field_1a = 1;
    r->field_c = 4;
    r->field_8 = 2;
    r->field_e = count;
    r->field_12 = 0;
    InitRecord *r2 = new_init(1);
    r->field_4 = r2;
    r2->field_1a = 1;
    r2->field_c = 4;
    r2->field_8 = 2;
    r2->field_e = 0;
    r2->field_12 = 0;
    InitCreateSymbolicSubrec(sect, last, 8, 0);
    put_init(init, nametab);
    to_be_emitted(sect, (sect->field_36 >> 5) & 1);
    if (DeferSymbolEmission) {
        sym = putsym(Symtab0, sect);
    }
    RtcMDCheckStackVars(f, sym);
    return last;
}
