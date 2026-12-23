// error.obj: the user level of a warning code, from the module's warning table
// (2005 reference: error.c GetWarnLevel).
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

extern __declspec(thread) map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, ModWarning> > *tls_6b0;
extern __declspec(thread) tagMOD tls_850;       // Module
extern __declspec(thread) unsigned tls_11560;   // LastWarnEntry

template <class K, class V, class Pr, class A>
__declspec(noinline) V &map<K, V, Pr, A>::operator[](const K &_Key)
{
    return _dummy;
}

// @ 0x100fa550 open 23% other: only the table walk is reconstructed; the original also has the map lookup (lower_bound over _Tree) inlined with its insert cold path around the operator[] call
int __fastcall GetWarnLevel(int code)
{
    WARNING_TABLE *tab = &(*tls_6b0)[&tls_850];
    unsigned n = tls_11560;

    for (unsigned i = 0; i < n; i++)
        if (tab->entries[i].code == code)
            return tab->entries[i].level;
    return 0;
}


