// RtcEmitSymb (gz.obj): emits the comdat of a run-time check symbol.
#include "tuple.h"

struct tagSSR;
struct tagSYMBOL;
struct INITIL {
    int field_0;                // 0x00
    INITIL *next;               // 0x04
    int field_8;                // 0x08
    int field_c;                // 0x0c
    int field_10;               // 0x10
    int field_14;               // 0x14
};
struct tagSSR2 {
    int field_0;                // 0x00
    int field_4;                // 0x04
    int flags;                  // 0x08
    char *name;                 // 0x0c
    char field_10[0x18];
    int key;                    // 0x28
    char field_2c[0xa];
    unsigned char field_36;     // 0x36
    tagSSR *seg;                // 0x37
};

extern int DeferSymbolEmission;
extern tagSSR **Symtab0;
extern int g_100163a4;
extern __declspec(thread) char tls_0[];

extern "C" void *__fastcall getmem(int pool, int size);
extern "C" size_t __cdecl strlen(const char *s);
#pragma intrinsic(strlen)
extern "C" int __cdecl strcpy_s(char *dst, size_t n, const char *src);
extern "C" int __cdecl strcat_s(char *dst, size_t n, const char *src);
int __fastcall newkey(int a, int b, tagSYMBOL *seg);
tagSSR *__fastcall newcomdat(int a, int k);
tagSSR *__fastcall libentry(const char *name, int a, int b);
INITIL *__fastcall new_init();
tagSSR *__fastcall newnametabwithname(int a, tagSSR **tab, int b, int c, int d, int e, int f, int g, int h);
void __fastcall SsrSegmap(tagSSR *dsr);
void __fastcall InitCreateSymbolicSubrec(void *ini, tagSSR *fn, int a, int b, tagSSR **tab);
void __fastcall put_init(INITIL *ini, tagSSR *dsr);
void __fastcall to_be_emitted(tagSSR *dsr, int flag);
void __fastcall putsym(void *a, tagSSR *b, int c);

// @ 0x1018dec0 open 75% regalloc: the whole call sequence is in place; the original aligns its frame (and esp,-8) so its locals are esp-relative, and it calls strcpy_s/strcat_s through the import while ours keeps ebp locals and direct calls
void __fastcall RtcEmitSymb(const char *name1, char *name2, tagSYMBOL *seg)
{
    tagSSR **tab;
    unsigned ptrsz;
    int k;
    tagSSR *comdat;
    tagSSR *fn;
    INITIL *ini;
    tagSSR *dsr;
    char *full;
    size_t n;

    if (DeferSymbolEmission) {
        tab = Symtab0;
    } else {
        char *state = tls_0;
        __assume(state != 0);
        tab = *(tagSSR ***)(state + 0xdcc8);
        tab = (tagSSR **)*((void **)tab + 6);
    }
    ptrsz = *(unsigned short *)(tls_0 + 0xdca0) & 0xfff;
    n = strlen(name1) + strlen(name2) + 1;
    full = (char *)getmem(4, n);
    strcpy_s(full, n, name1);
    strcat_s(full, n, name2);
    k = newkey(4, 2, seg);
    comdat = newcomdat(g_100163a4, k);
    fn = libentry(name1, 0, 0);
    ini = new_init();
    dsr = newnametabwithname(0, tab, 3, ptrsz, 2, 0, 4, 0xa0, 1);
    *(unsigned *)((char *)comdat + 0x43) = ptrsz;
    ((tagSSR2 *)dsr)->name = full;
    ini->field_10 = ((tagSSR2 *)dsr)->key;
    SsrSegmap(dsr);
    InitCreateSymbolicSubrec((char *)ini + 4, fn, 0, 2, tab);
    put_init(ini, dsr);
    to_be_emitted(dsr, (((tagSSR2 *)dsr)->field_36 >> 5) & 1);
    putsym((void *)name1, dsr, 0);
    putsym(Symtab0, dsr, 0);
}



