// @ 0x100fa340 open 66% frame: the original has an 8-aligned frame (and esp,-8) with esp-relative locals, ours an ebp frame; the cached TLS pointer vs LastWarnEntry in edi and the cold placement of the 0x2ea test follow from it 66%
// error.obj: #pragma warning sets the user level of a warning code
// (2005 reference: error.c:219; 17.00 takes the code first and uses a map of tables).
#include "pool.h"
#include <utility>

struct tagMOD {
    char field_0[1];
};

struct WARNENT {
    short code;
    short level;
};
class WARNING_TABLE {
public:
    WARNENT entries[631];           // 0x9dc bytes
};
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;

template <class K, class V, class Pr, class A> class map {
public:
    __declspec(noinline) V &operator[](const K &_Key);
    V _dummy;
};

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);

extern __declspec(thread) map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, ModWarning> > *tls_6b0;
extern __declspec(thread) tagMOD tls_850;       // Module
extern __declspec(thread) int tls_dd30;         // FromInlining
extern __declspec(thread) unsigned tls_11560;   // LastWarnEntry
extern __declspec(thread) tagMOD tls_ebbc;      // ModuleOfInliner

short __fastcall MergeInlineeWarning(short caller, short inlinee);
__declspec(noreturn) void assert(const unsigned short *file, int line);
extern const unsigned short g_100194a0[];

template <class K, class V, class Pr, class A>
__declspec(noinline) V &map<K, V, Pr, A>::operator[](const K &_Key)
{
    return _dummy;
}

void __fastcall SetUserWarningLevel(short code, short level)
{
    tagMOD *m = &tls_850;
    if (tls_dd30)
        m = &tls_ebbc;
    WARNING_TABLE *tab = &(*tls_6b0)[m];
    unsigned n = tls_11560;

    if (code < 700)
        code += 700;
    if (tls_dd30 && code == 0x2ea)
        return;

    unsigned i;
    for (i = 0; i < n; i++)
        if (tab->entries[i].code == code)
            break;
    if (i < n) {
        if (!tls_dd30)
            tab->entries[i].level = level;
        else
            tab->entries[i].level = MergeInlineeWarning(tab->entries[i].level, level);
        return;
    }
    if (n >= 0x277)
        assert(g_100194a0, 0x140);
    tab->entries[n].code = code;
    if (tls_dd30)
        level = MergeInlineeWarning(0, level);
    tab->entries[n].level = level;
    tls_11560 = n + 1;
}
