// build: ltcg
// @ 0x10064dc0 open 79%
// MscDeleteUnrefSsr: under /LTCG /OPT:REF free an unreferenced ssr (other than __fltused);
// returns 1 if freed. From misc.obj. The shape is the 2005 source's (misc.c); the field
// offsets, the module check (thread-local global state + BGI flag) are the 2012 ones.
// TLS is reached the way the original does: fs:[0x2c] -> tls_index slot -> block base;
// __declspec(thread) would emit fs:[0] instead (see src/globopt/symavail.cpp).
#include <string.h>

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;          // 0x00
    char *name;               // 0x04
    char field_08[0x18];
    unsigned flags;           // 0x20
    char field_24[0x20];
    void *field_44;           // 0x44
    char field_48[0x15];
    unsigned short field_5d;  // 0x5d
};
#pragma pack(pop)

struct tagGLOBALSTATE {
    char field_0[0x398];
    unsigned char flags_398;  // 0x398
};

extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;                          // the module's TLS slot index
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, OptRef;
extern int g_103e794c;                         // BGIEnabled
extern char g_10018724[];                      // the "__fltused" name compared below

int SsrFree(tagSYMBOL *);

static __forceinline tagGLOBALSTATE *tls_state()
{
    return *(tagGLOBALSTATE **)((char *)((void **)__readfsdword(0x2c))[tls_index] + 0x850);
}

unsigned char __fastcall MscDeleteUnrefSsr(tagSYMBOL *ssr)
{
    if (Ltcg.value != 0 && OptRef.value != 0 && ssr->field_5d == 0 && (ssr->flags & 0x2000) == 0)
    {
        if (g_103e794c != 0 && tls_state() == 0)
            return 0;
        if ((tls_state()->flags_398 & 2) != 0 && (ssr->flags & 0x2000000) != 0)
            return 0;
        if (((unsigned)ssr->field_44 & 1) == 0 &&
            memcmp(ssr->name, g_10018724, 10) != 0)
            return (unsigned char)SsrFree(ssr);
    }
    return 0;
}
