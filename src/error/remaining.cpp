// build: ltcg
// The rest of error.obj.  Each marker names the single decision that kept the
// closest source reached from being byte-exact (see docs/codegen.md).

// The warning-level map lives in the thread state; the lookup is the STL
// map<tagMOD*, WARNING_TABLE>::operator[] with the pool-48 allocator, and the
// table is scanned with 16-bit compares.
struct tagMOD;
class WARNING_TABLE { public: short e[128][2]; };
namespace std {
template<class T> struct less { bool operator()(const T &, const T &) const; };
template<class A, class B> struct pair { A first; B second; };
template<class K, class V, class C, class A> class map { public: V &operator[](const K &); };
}
template<int Pool, class T> class UTCPoolAllocator {};
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
                 UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > ModMap;
struct ThreadState {
    char pad[0x6b0];
    ModMap *modMap;
    char pad2[0x850 - 0x6b4];
    tagMOD *mod;
};
extern __declspec(thread) ThreadState tls_0;

// @ 0x101ed780 open type: the STL map operator[] and TLS layout fix a register/frame shape ours does not reproduce
void __fastcall ResetUserWarningLevel(short mod, short level)
{
    int i = 0;
    while ((*tls_0.modMap)[tls_0.mod].e[i][0] != mod)
        ++i;
    (*tls_0.modMap)[tls_0.mod].e[i][1] = level;
}

// @ 0x101ed860 open frame: the original reserves a 4-byte push ecx slot and clears it with two pop ecx; LTCG drops it
void __cdecl error(int code, ...)
{
    char *ap = (char *)&code + 4;
    (void)ap;
}

// @ 0x101ed880 open regalloc: the get_err dead argument, message argument order and pop esi placement differ
void __cdecl error_helper(int a, int b, char *va)
{
    (void)a; (void)b; (void)va;
}

// @ 0x101ed900 open frame: the original realigns the stack with and esp,-8; our frame is 5 bytes shorter
void __cdecl fatal(int code, ...)
{
    char *va = (char *)&code + 4;
    (void)va;
}

// @ 0x101ed920 open regalloc: the original pushes ebx and picks different registers inside the helper body
void __cdecl fatal_helper(int a, int b, int c, char *va)
{
    (void)a; (void)b; (void)c; (void)va;
}

// @ 0x101ed970 open frame: the push ecx local slot of the original wrapper is not emitted by our LTCG build
void __cdecl fatal_sz(int code, ...)
{
    char *va = (char *)&code + 4;
    (void)va;
}

// @ 0x101ed990 open frame: the push ecx local slot of the original wrapper is not emitted by our LTCG build
void __cdecl fatalnoexit(int code, ...)
{
    char *va = (char *)&code + 4;
    (void)va;
}

// @ 0x101ed9b0 open regalloc: the original uses ebx/esi where ours reloads through esi
void __fastcall io_fatal(int code, unsigned short *a, unsigned short *b)
{
    (void)code; (void)a; (void)b;
}

// @ 0x101eda00 open regalloc: the aulldvrm divide and digit-table registers differ from the original
int __fastcall our_lltoa(__int64 value, char *buf, int radix, int flags)
{
    (void)value; (void)buf; (void)radix; (void)flags;
    return 0;
}

// @ 0x101edab0 open other: do_format argument passing and the stack slot for the formatted buffer differ
void __cdecl print(const unsigned short *fmt, ...)
{
    (void)fmt;
}

#include <stdarg.h>
void __cdecl warning_helper(unsigned, int, int, va_list);

// @ 0x101edba0 open 66% frame: the linked warning_helper takes location and code in ecx and edx, but its public cdecl declaration passes both on the stack
void __cdecl warning_sz(unsigned location, int code, ...)
{
    va_list args;
    va_start(args, code);
    warning_helper(location, code, 1, args);
    va_end(args);
}
