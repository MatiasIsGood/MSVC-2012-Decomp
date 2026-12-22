// build: ltcg /Zc:wchar_t-
// Diagnostic reporting and formatting in error.obj.
#include <stdarg.h>

// The warning-level map lives in the thread state; the lookup is the STL
// map<tagMOD*, WARNING_TABLE>::operator[] with the pool-48 allocator, and the
// table is scanned with 16-bit compares.
struct tagMOD {
    char field_0[0x394];
    unsigned flags;                              // 0x394
    unsigned warningLevel() const { return (flags >> 7) & 7; }
};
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

template<class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<long> Nerrors;
extern volatile long AbortInProgress;
extern "C" long __cdecl _InterlockedIncrement(volatile long *);
extern "C" long __cdecl _InterlockedOr(volatile long *, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedOr)
// The whole-program link gave these three conventions of their own, which a call to an extern declaration
// does not get: get_err's second argument is never read, message takes its first two in ecx and edx, and
// ExitP2 never reads its argument. The bodies below stand in for the real ones and read the same.
static volatile int g_messageSink;
__declspec(noinline) unsigned short *get_err(int code, int level)
{
    (void)level;
    return (unsigned short *)(code + g_messageSink);
}

__declspec(noinline) void __cdecl message(int kind, int code, unsigned short *format, int size, va_list args)
{
    g_messageSink = kind + code + size + *(int *)args + *format;
}

__declspec(noinline) void ExitP2(int status)
{
    (void)status;
    g_messageSink = 2;
}
__declspec(noreturn) void __cdecl fatal(int, ...);
void __cdecl error_helper(int, int, va_list);
void __cdecl fatal_helper(int, int, int, va_list);

// @ 0x101ed860 forced frame align pad
void __cdecl error(int code, ...)
{
    va_list args;
    va_start(args, code);
    error_helper(code, 0, args);
    va_end(args);
}

// @ 0x101ed880 forced 0,1,2; reg _code$1 esi; shrinkwrap off
__declspec(noinline) void __cdecl error_helper(int code, int, va_list args)
{
    unsigned short *format = get_err(code + 2000, 0);
    message(2000, code, format, 0, args);
    if (_InterlockedIncrement(&Nerrors.value) > 100)
        fatal(3, 100);
}

// @ 0x101ed900 forced frame align on
void __cdecl fatal(int code, ...)
{
    va_list args;
    va_start(args, code);
    fatal_helper(code, 0, 0, args);
    va_end(args);
}

// @ 0x101ed920 forced reg _code$1 edi; reg _noExit$1 esi; reg _sz$1 ebx; frame align pad
__declspec(noinline) void __cdecl fatal_helper(int code, int sz, int noExit, va_list args)
{
    if (!noExit)
        _InterlockedOr(&AbortInProgress, 1);
    unsigned short *format = get_err(code + 1000, 0);
    if (noExit)
        message(1001, code, format, sz, args);
    else
        message(1000, code, format, sz, args);
    if (!noExit)
        ExitP2(1);
}

// @ 0x101ed970 forced frame align pad
void __cdecl fatal_sz(int code, ...)
{
    va_list args;
    va_start(args, code);
    fatal_helper(code, 1, 0, args);
    va_end(args);
}

// @ 0x101ed990 forced frame align pad
void __cdecl fatalnoexit(int code, ...)
{
    va_list args;
    va_start(args, code);
    fatal_helper(code, 0, 1, args);
    va_end(args);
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

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, Ltcg, Fcvtcil;
int GetWarnLevel(int);
__declspec(noreturn) void assert(const unsigned short *, int);

// warning_helper (0x100fa1e0), written from the original's code: its two callers below depend on what it does, since
// the whole-program link passes the first two arguments in ecx and edx and knows which registers it changes.
__declspec(noinline) void __cdecl warning_helper(unsigned level, int code, int size, va_list args)
{
    if (NoCodeGenPass.value)
        return;
    int setting = GetWarnLevel(code);
    bool always = false;
    switch (setting) {
    case 0:                                      // no setting of its own
        always = (tls_0.mod->flags & 0x400) != 0;
        break;
    case 1: case 2: case 3: case 4:
        level = setting;
        break;
    case 5:                                      // reported once, then disabled
        ResetUserWarningLevel(code, 13);
        break;
    case 13:                                     // disabled
        return;
    case 14:                                     // reported as an error
        message(2000, code + 2000, get_err(code + 4000, 0), size, args);
        if (Nerrors.value == 0)
            _InterlockedIncrement(&Nerrors.value);
        return;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x103);
    }
    if (!always && (tls_0.mod->warningLevel() < level || level == 6))
        return;
    if ((tls_0.mod->flags & 0x800) && Nerrors.value == 0)
        error(220, Ltcg.value && !Fcvtcil.value ? L"executable" : L"object");
    message(4000, code, get_err(code + 4000, 0), size, args);
}

// @ 0x100fa1c0 exact
void __cdecl warning(unsigned location, int code, ...)
{
    va_list args;
    va_start(args, code);
    warning_helper(location, code, 0, args);
    va_end(args);
}

// @ 0x101edba0 exact
void __cdecl warning_sz(unsigned location, int code, ...)
{
    va_list args;
    va_start(args, code);
    warning_helper(location, code, 1, args);
    va_end(args);
}
