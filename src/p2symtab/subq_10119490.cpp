// @ 0x10119490 open 73% regalloc: the source is the 2005 reconstruction of the same function (undname into the thread buffers, "`adjustor" thunk rewriting with "[thunk]:", size 0x1018 for the offset output) and the import calls are dllimport, but c2 keeps adj/out in stack slots (frame 0x10) where the original has them in edi/esi (frame 8), and it computes the flags as a branchless mask instead of the original's 0x80/0x1000 + or 0x800 branches; the profile's cold-block placement is not reproduced either
#include <intrin.h>
#include <string.h>
#pragma intrinsic(strlen, strcpy, strcat)

// The thread block is reached through the TIB's TLS array; the fields below are
// the undname buffers at their original offsets.
extern "C" unsigned long _tls_index;
extern "C" __declspec(dllimport) char *__cdecl __unDName(char *, const char *, int,
                                  void *(__cdecl *)(unsigned), void (__cdecl *)(void *), unsigned short);

void *__cdecl undname_getmem(unsigned size);
void __cdecl undname_freemem(void *memory);
extern unsigned short g_10018870[];
extern char g_100188d4[];
extern char g_100188e0[];
__declspec(noreturn) void assert(const unsigned short *, int);

struct ThreadState {
    char pad_0[0x1858];
    char bufname[0x1020];    // 0x1858
    char bufname2[0x1020];   // 0x2878
};

// Undecorates name into the thread's buffer; an "`adjustor{N}'" thunk gets "[thunk]:" in front.
// a2 != 0 = listing form (shorter flags).
char *__fastcall cxx_undname_aux(char *name, int a2, int a3)
{
    ThreadState *tls = ((ThreadState **)__readfsdword(0x2c))[_tls_index];
    char *adj = 0;
    char *out = tls->bufname;
    int size = 0x1020;
    unsigned flags = ((a2 != 0 ? 0xfffff080 : 0) + 0x1000) | 0x800;

    if (a2 == 0 && a3 != 0) {
        char *p;
        __unDName(tls->bufname, name, 0x1020, undname_getmem, undname_freemem, 0);
        p = strstr(tls->bufname, g_100188d4);
        if (p != 0) {
            adj = strchr(tls->bufname, '\'');
            if (adj == 0)
                assert(g_10018870, 0xb42);
            adj[1] = 0;
            adj = p;
            if (strlen(p) >= 0x1020)
                assert(g_10018870, 0xb46);
            strcpy_s(tls->bufname2, 0x1020, p);
            adj = tls->bufname2;
            strcpy_s(tls->bufname, 0x1020, g_100188e0);
            out = tls->bufname + 8;
            size = 0x1018;
        }
    }
    __unDName(out, name, size, undname_getmem, undname_freemem, flags);
    if (adj != 0) {
        if (strlen(tls->bufname) + strlen(adj) > 0x101e)
            assert(g_10018870, 0xb5b);
        strcat_s(tls->bufname, 0x1020, adj);
    }
    return tls->bufname;
}
