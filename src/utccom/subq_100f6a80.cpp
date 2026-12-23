// build: /EHs-c-
// @ 0x100f6a80 open 72% other: the __try/__except scope table differs (filter/handler entries), so the SEH prolog and table contents do not match; body otherwise follows the 2005 reference
// CCOFF::XEnumContrib::Next(celt, rgelt, fetched) from utccom.obj: hands out the section btree's
// contributions as IObjectContribs, in a __try/__except. Follows the 2005 reference
// (MSVC-2005-Decomp/c2/utccom.c:683) with the layouts of the matched src/utccom/com_interfaces.cpp.
#include <excpt.h>

struct _GUID {
    unsigned long a;
    unsigned short b, c;
    unsigned char d[8];
};
struct IObjectContrib;

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long *);
extern "C" __declspec(dllimport) void *__cdecl malloc(unsigned);
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);

struct InterfaceEntry {
    const _GUID *id;
    const void *address;
};
extern const InterfaceEntry _CObjectContrib_interfaceEntries[];
extern const unsigned long g_100067cc[];
extern "C" const _GUID GUID_a461e470_911e_11d1_a712_0060083e8c78;
extern "C" const _GUID IID_IUnknown;

extern int AbortInProgress;
void ExitPass(int);

struct CoffTable {
    char field_0[0x20];
    unsigned long count;
    void *Foreach(int reset);
};
extern CoffTable *g_103e6fe0;

struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];

struct CObjectContrib {
    void *contrib;                  // 0x00
    volatile long references;       // 0x04
    struct XObjectContrib {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual long __stdcall ISection(unsigned long *);
    } contribution;                 // 0x08
    CObjectContrib() : references(0) {}
    long ExternalQueryInterface(const _GUID *, void **);
};

struct CCOFF {
    struct XEnumContrib {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
        virtual unsigned long __stdcall Release();
        virtual long __stdcall Next(unsigned long celt, IObjectContrib **rgelt, unsigned long *fetched);
    };
    int field_0;
    XEnumContrib contributions;     // 0x04
};

long ComExceptFilter(unsigned);

template<class T> __forceinline void *AllocateRecycled(tagRECYCLEDATA &cache)
{
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(T));
}

// The interface table lookup the original inlined from ExternalQueryInterface.
__forceinline long CObjectContrib::ExternalQueryInterface(const _GUID *id, void **out)
{
    for (unsigned i = 0; _CObjectContrib_interfaceEntries[i].id; ++i) {
        if (memcmp(_CObjectContrib_interfaceEntries[i].id, id, sizeof(_GUID)) == 0) {
            *out = (char *)this + g_100067cc[i];
            InterlockedIncrement(&references);
            return 0;
        }
    }
    if (memcmp(&IID_IUnknown, id, sizeof(_GUID)) == 0) {
        *out = &contribution;
        InterlockedIncrement(&references);
        return 0;
    }
    *out = 0;
    return 0x80004002;
}

long __stdcall CCOFF::XEnumContrib::Next(unsigned long celt, IObjectContrib **rgelt, unsigned long *fetched)
{
    __try {
        *fetched = 0;
        *rgelt = 0;
        while (*fetched < celt) {
            void *contrib = g_103e6fe0->Foreach(0);
            if (!contrib)
                break;
            CObjectContrib *o = (CObjectContrib *)AllocateRecycled<CObjectContrib>(RecycleData[1]);
            if (!o)
                return 0x8007000e;
            o->contrib = contrib;
            void *iface;
            o->ExternalQueryInterface(&GUID_a461e470_911e_11d1_a712_0060083e8c78, &iface);
            rgelt[*fetched] = (IObjectContrib *)iface;
            ++*fetched;
        }
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode())) {
        return 0x80004004;
    }
}
