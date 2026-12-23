// @ 0x101156c0 open 85% regalloc: the original keeps the string in ebx/edi, made in [ebp-4] and the tls base in [ebp-8] with an ebp-relative 0xc frame; ours keeps made in ebx, the tls base in [ebp-4] and uses a 0x10 frame. The strlen shape and the init-list chain otherwise line up; the original's two rare blocks (tls table choice) are cold in the original only.
// RtcEmitVarNameToInitIl: emits a variable's name as an init list on its
// initializer symbol, gz.obj.
#include <stddef.h>

struct tagSYMBOL;
struct tagSYMTAB;
struct initil;

struct tagSYMBOL {
    char field_0[4];
    char *field_4;                                  // +4
    int field_8;
    int field_c;                                    // +0xc
    char field_10[0x18];
    int field_28;                                   // +0x28
};

struct tagSYMTAB { int field_0; };
extern tagSYMTAB Symtab0;
extern unsigned char DeferSymbolEmission;
extern int tls_index;

struct ThreadState {
    char pad_0[0xdccc];
    tagSYMBOL **field_dccc;                         // +0xdccc
    char pad_dcd0[0xe0c8 - 0xdcd0];
    int field_e0c8;                                // +0xe0c8
    char pad_e0cc[0xf704 - 0xe0cc];
    tagSYMTAB *field_f704;                         // +0xf704
};
extern __declspec(thread) ThreadState tls_0;

#pragma pack(push, 1)
struct initil {
    int field_0;                                   // +0x00
    initil *field_4;                               // +0x04
    int field_8;                                   // +0x08
    unsigned short field_cw;                       // +0x0c
    union {
        __int64 field_q;                           // +0x0e
        struct {
            char pad_0e[2];
            int field_10;                          // +0x10
        };
    };
    int field_16;                                  // +0x16
    int field_1a;                                  // +0x1a
};
#pragma pack(pop)

enum INIT_TYPE { INIT_0, INIT_1 };
enum tagMEMPOOL { POOL_0, POOL_4 = 4 };

static __forceinline int StrLen(const char *s)
{
    const char *e = s;
    while (*e++)
        ;
    return (int)(e - s - 1);
}

char *getmem(unsigned, unsigned);
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short,
                             tagMEMPOOL, int, unsigned long, unsigned char, int);
initil *new_init(INIT_TYPE);
initil *put_init(initil *, tagSYMBOL *);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, int);
void SsrSegmap(tagSYMBOL *, int);
void AssociateInitSymbol(tagSYMBOL *);
void to_be_emitted(tagSYMBOL *);
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, size_t, const char *, ...);
extern const char g_10016870[], g_10016894[];

tagSYMBOL *__fastcall RtcEmitVarNameToInitIl(tagSYMBOL *var)
{
    char *name = var->field_4;
    int len = StrLen(name);
    int defer = DeferSymbolEmission;
    tagSYMTAB *tab = defer ? &Symtab0 : tls_0.field_f704;
    tagSYMBOL *made = newnametabwithname(0, tab, 6, len + 1, 4, (tagMEMPOOL)(defer ? 4 : 0), 4, 0x80, 0, 0);
    char *str = (*tls_0.field_dccc)->field_4;
    int len2 = StrLen(str);
    int size = len2 + 0x15;
    char *buf = getmem(4, size);
    int counter = tls_0.field_e0c8++;
    sprintf_s(buf, size, g_10016894, str, g_10016870, counter);
    made->field_c = 0;
    made->field_4 = buf;
    SsrSegmap(made, 0);
    AssociateInitSymbol(made);
    initil *init = new_init(INIT_0);
    init->field_10 = made->field_28;
    initil **link = &init->field_4;
    char *p = name;
    while (*p) {
        *link = new_init(INIT_1);
        (*link)->field_1a = 1;
        (*link)->field_cw = 1;
        (*link)->field_8 = 2;
        (*link)->field_q = (signed char)*p;
        link = &(*link)->field_4;
        p++;
    }
    *link = new_init(INIT_1);
    (*link)->field_1a = 1;
    (*link)->field_cw = 1;
    (*link)->field_8 = 2;
    (*link)->field_q = 0;
    put_init(init, made);
    to_be_emitted(made);
    if (DeferSymbolEmission)
        return putsym(&Symtab0, made, 0);
    return putsym(tls_0.field_f704, made, 0);
}
