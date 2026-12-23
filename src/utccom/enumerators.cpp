// The enumerators of utccom.obj: each Next() wraps the next records in objects of their own and hands out one interface
// of each.
// build: ltcg /Ob1 /EHs-c- /GS
#include <excpt.h>
#include <string.h>

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern "C" __declspec(dllimport) void *__cdecl malloc(unsigned);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long *);

struct _GUID;
extern "C" const _GUID IID_IUnknown;
extern "C" const _GUID _GUID_18851ad0_910f_11d1_a712_0060083e8c78;       // IPublicSym
extern "C" const _GUID _GUID_a461e470_911e_11d1_a712_0060083e8c78;       // IObjectContrib
extern "C" const _GUID _GUID_63c3815f_9ffa_48cd_8b2b_472e795fba94;       // ICOFFAuxSym
extern "C" const _GUID _GUID_b966f266_47c9_42ee_bf73_e8b006231883;       // ICOFFSymRW
extern "C" const _GUID _GUID_cbdfd0d1_b21f_11d1_a71b_0060083e8c78;       // ICOFFSymRO
struct IPublicSym;
struct IObjectContrib;
struct ICOFFAuxSym;
struct ICOFFSymRO;
struct ICOFFSymRW;

struct tagMOD;
struct tagSYMBOL;
struct tagCOFF_PHYSSECT;
tagSYMBOL *LtcgGetNextSym(tagMOD *);
void *CoffGetNextAuxSym(unsigned long *);
void *CoffGetSym(unsigned *, unsigned *);

extern int g_103fa9c8, g_103fa9c4;          // 1 once the position below has been set up
extern unsigned long g_103fa9cc;            // where the enumeration of the auxiliary records stands
extern unsigned g_10304034;                 // and the one of the symbols: both enumerators share it

// These two are in object_maps.cpp and auxiliary.cpp; the calls below have them expanded in place, with only the part
// for "the next one" left.
static __forceinline void *LtcgGetNextCOFFAuxSym(unsigned long)
{
    if (!(g_103fa9c8 & 1)) {
        g_103fa9c8 |= 1;
        g_103fa9cc = 0;
    }
    return CoffGetNextAuxSym(&g_103fa9cc);
}
static __forceinline void *LtcgGetNextCOFFSym(int explicitIndex, unsigned long *index)
{
    if (!(g_103fa9c4 & 1)) {
        g_103fa9c4 |= 1;
        g_10304034 = 0;
    }
    if (explicitIndex) {
        if (!index) {
            g_10304034 = 0;
            return 0;
        }
        unsigned next = *index + 1;
        return CoffGetSym(&next, (unsigned *)index);
    }
    return CoffGetSym(&g_10304034, (unsigned *)index);
}

template<unsigned N, class T> class BTree {
public:
    T *Foreach(bool);
    T *Find(unsigned);
};
extern BTree<10, tagCOFF_PHYSSECT> *g_103e6fe0;                          // the sections of the object being made

// Freed objects of each class, kept for the next one.
struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];

struct tagINTERFACEENTRY {
    const _GUID *iid;
    unsigned offset;
};
extern const tagINTERFACEENTRY _CObjectContrib_interfaceEntries[], _CCOFFSym_interfaceEntries[];

static __forceinline void *Recycled(int kind, unsigned size)
{
    tagRECYCLEDATA &cache = RecycleData[kind];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(size);
}

// Looks the interface up in a table of the class; IUnknown is its first interface.
#define QUERY_INTERFACES(entries, primary)                                      \
    const _GUID *id;                                                           \
    for (unsigned i = 0; (id = entries[i].iid) != 0; ++i) {                   \
        if (!memcmp(iid, id, 16)) {                                            \
            *out = (char *)this + entries[i].offset;                           \
            InterlockedIncrement(&references);                                 \
            return 1;                                                          \
        }                                                                      \
    }                                                                          \
    if (!memcmp(iid, &IID_IUnknown, 16)) {                                     \
        *out = &primary;                                                       \
        InterlockedIncrement(&references);                                     \
        return 1;                                                              \
    }                                                                          \
    *out = 0;                                                                  \
    return 0;

struct CPublicSym {
    tagSYMBOL *symbol;
    long references;
    struct XPublicSym { virtual unsigned long __stdcall Release(); } publicSym;
    static void *operator new(unsigned);
    __forceinline CPublicSym() { symbol = 0; references = 0; }
    int ExternalQueryInterface(const _GUID *, void **);
};

struct CObjectContrib {
    tagCOFF_PHYSSECT *section;
    long references;
    struct XObjectContrib { virtual unsigned long __stdcall Release(); } contribution;
    static void *operator new(unsigned);
    static __forceinline void *operator new(unsigned size, int) { return Recycled(1, size); }     // the same, in place
    __forceinline int QueryContrib(const _GUID *iid, void **out)
    {
        QUERY_INTERFACES(_CObjectContrib_interfaceEntries, contribution)
    }
    __forceinline CObjectContrib() { references = 0; }
    int ExternalQueryInterface(const _GUID *, void **);
};

struct CCOFFAuxSym {
    void *record;
    long references;
    struct XCOFFAuxSym { virtual unsigned long __stdcall Release(); } aux;
    static __forceinline void *operator new(unsigned size) { return Recycled(3, size); }
    __forceinline CCOFFAuxSym() { references = 0; }
    int ExternalQueryInterface(const _GUID *, void **);
};

void *CPublicSym::operator new(unsigned size) { return Recycled(4, size); }
void *CObjectContrib::operator new(unsigned size) { return Recycled(1, size); }

struct CC2 {
    CC2();
    struct XEnumPublics { virtual long __stdcall Next(unsigned long, IPublicSym **, unsigned long *); } publics;
    struct XCOFFObj { virtual long __stdcall GetContribForISec(unsigned long, IObjectContrib **); } object;
};
struct CCOFF {
    CCOFF();
    struct XEnumContrib { virtual long __stdcall Next(unsigned long, IObjectContrib **, unsigned long *); } contribs;
    struct XEnumCOFFSymRO { virtual long __stdcall Next(unsigned long, ICOFFSymRO **, unsigned long *); } symbolsRO;
    struct XEnumCOFFSymRW { virtual long __stdcall Next(unsigned long, ICOFFSymRW **, unsigned long *); } symbolsRW;
};
struct CCOFFSym {
    void *record;
    unsigned long index;
    int field_8;
    long references;
    struct XEnumAuxSym { virtual long __stdcall Next(unsigned long, ICOFFAuxSym **, unsigned long *); } auxSyms;
    struct XCOFFSymRO { virtual unsigned long __stdcall Release(); } symbolRO;
    struct XCOFFSymRW { virtual unsigned long __stdcall Release(); } symbolRW;
    static __forceinline void *operator new(unsigned size) { return Recycled(2, size); }
    __forceinline CCOFFSym() { references = 0; field_8 = 0; }
    int ExternalQueryInterface(const _GUID *, void **);
    // Written out here: the original has this one expanded in place.
    __forceinline int QueryRO(const _GUID *iid, void **out)
    {
        QUERY_INTERFACES(_CCOFFSym_interfaceEntries, symbolRO)
    }
};

// Constructors out of line emit the tables of the interfaces, so that the whole-program link leaves the methods their
// public stdcall convention.
CC2::CC2() {}
CCOFF::CCOFF() {}

// @ 0x101174d0 forced 0,1,2,3,4,6,8,9,11,15,5,10/7,12,13,14
long __stdcall CC2::XEnumPublics::Next(unsigned long wanted, IPublicSym **out, unsigned long *fetched)
{
    *fetched = 0;
    *out = 0;
    __try {
        while (*fetched < wanted) {
            tagSYMBOL *symbol = LtcgGetNextSym(0);
            if (!symbol)
                break;
            CPublicSym *object = new CPublicSym;
            if (!object)
                return 0x8007000e;
            object->symbol = symbol;
            IPublicSym *result;
            object->ExternalQueryInterface(&_GUID_18851ad0_910f_11d1_a712_0060083e8c78, (void **)&result);
            out[*fetched] = result;
            ++*fetched;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x1011fde0 forced 0,1,2,4,5,6,8,9,11,13,14,16,20,7,10,15/3,12,17,18,19
long __stdcall CCOFFSym::XEnumAuxSym::Next(unsigned long wanted, ICOFFAuxSym **out, unsigned long *fetched)
{
    __try {
        *fetched = 0;
        *out = 0;
        while (*fetched < wanted) {
            void *record = LtcgGetNextCOFFAuxSym(~0ul);
            if (!record)
                break;
            CCOFFAuxSym *object = new CCOFFAuxSym;
            if (!object)
                return 0x8007000e;
            object->record = record;
            ICOFFAuxSym *result;
            object->ExternalQueryInterface(&_GUID_63c3815f_9ffa_48cd_8b2b_472e795fba94, (void **)&result);
            out[*fetched] = result;
            ++*fetched;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x101196b0 forced 0,2,3,5,7,9,13,4,8/1,6,10,11,12
long __stdcall CC2::XCOFFObj::GetContribForISec(unsigned long index, IObjectContrib **out)
{
    __try {
        tagCOFF_PHYSSECT *section = g_103e6fe0->Find(index);
        if (!section)
            return 0x80004005;
        CObjectContrib *object = new CObjectContrib;
        if (!object)
            return 0x8007000e;
        object->section = section;
        IObjectContrib *result;
        object->ExternalQueryInterface(&_GUID_a461e470_911e_11d1_a712_0060083e8c78, (void **)&result);
        *out = result;
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x100f6a80 forced 0,1,2,3,4,6,7,9,11,12,13,14,15,20,21,23,27,5,8,16,22/10,17,18,19,24,25,26
long __stdcall CCOFF::XEnumContrib::Next(unsigned long wanted, IObjectContrib **out, unsigned long *fetched)
{
    __try {
        *fetched = 0;
        *out = 0;
        while (*fetched < wanted) {
            tagCOFF_PHYSSECT *record = g_103e6fe0->Foreach(false);
            if (!record)
                break;
            CObjectContrib *object = new (0) CObjectContrib;
            if (!object)
                return 0x8007000e;
            object->section = record;
            IObjectContrib *result;
            object->QueryContrib(&_GUID_a461e470_911e_11d1_a712_0060083e8c78, (void **)&result);
            out[*fetched] = result;
            ++*fetched;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x1011ffb0 forced 0,1,2,4,5,6,8,9,11,13,14,16,20,10,15/3,7,12,17,18,19
long __stdcall CCOFF::XEnumCOFFSymRW::Next(unsigned long wanted, ICOFFSymRW **out, unsigned long *fetched)
{
    unsigned long index;
    __try {
        *fetched = 0;
        *out = 0;
        while (*fetched < wanted) {
            void *record = LtcgGetNextCOFFSym(0, &index);
            if (!record)
                break;
            CCOFFSym *object = new CCOFFSym;
            if (!object)
                return 0x8007000e;
            object->record = record;
            object->index = index;
            ICOFFSymRW *result;
            object->ExternalQueryInterface(&_GUID_b966f266_47c9_42ee_bf73_e8b006231883, (void **)&result);
            out[*fetched] = result;
            ++*fetched;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x1017b230 forced 0,1,2,4,5,6,8,9,11,13,14,15,16,17,22,23,25,29,7,10,18,24/3,12,19,20,21,26,27,28
long __stdcall CCOFF::XEnumCOFFSymRO::Next(unsigned long wanted, ICOFFSymRO **out, unsigned long *fetched)
{
    unsigned long index;
    __try {
        *fetched = 0;
        *out = 0;
        while (*fetched < wanted) {
            void *record = LtcgGetNextCOFFSym(0, &index);
            if (!record)
                break;
            CCOFFSym *object = new CCOFFSym;
            if (!object)
                return 0x8007000e;
            object->record = record;
            object->index = index;
            ICOFFSymRO *result;
            object->QueryRO(&_GUID_cbdfd0d1_b21f_11d1_a71b_0060083e8c78, (void **)&result);
            out[*fetched] = result;
            ++*fetched;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}
