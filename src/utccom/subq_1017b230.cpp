// utccom.obj: COM wrappers around the COFF symbol reader - the symbol enumerator.
#include <excpt.h>

struct _GUID;
struct ICOFFSymRO;
struct IUnknown;
struct COFFSYM;

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long *);
extern "C" __declspec(dllimport) void *__cdecl malloc(unsigned size);
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
extern "C" const _GUID IID_IUnknown;
extern "C" const _GUID GUID_cbdfd0d1_b21f_11d1_a71b_0060083e8c78;

extern int g_103fa9c4;
extern unsigned g_10304034;
extern int g_103e5e88;
extern void *g_103e5e8c[];
extern int g_10005df8[];
extern void *g_102e1218;

struct InterfaceEntry {
    const _GUID *iid;
    int offset;
};
extern InterfaceEntry _CCOFFSym_interfaceEntries[];

struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];

struct _EXCEPTION_POINTERS;
long __stdcall ComExceptFilter(_EXCEPTION_POINTERS *ep);
void __stdcall ExitPass(int code);

struct CCOFFSym;

struct CCOFFSym {
    char field_0[8];
    int field_8;
    volatile long references;
    struct XEnumAuxSym {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall Release();
    } aux;                                          // 0x10
    struct XCOFFSymRO {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } symbolRO;                                     // 0x14
    struct XCOFFSymRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual long __stdcall FCOMSymbol(int *);
        virtual long __stdcall EnumAuxSym(IUnknown **);
    } symbolRW;                                     // 0x18

    CCOFFSym(COFFSYM *sym, unsigned index);
    static void *operator new(unsigned size);
    static void *operator new(unsigned size, void *p) { return p; }
};

template<class T> __forceinline void *AllocateRecycled(tagRECYCLEDATA &cache)
{
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(T));
}

void *CCOFFSym::operator new(unsigned)
{
    return AllocateRecycled<CCOFFSym>(RecycleData[2]);
}

CCOFFSym::CCOFFSym(COFFSYM *sym, unsigned index)
{
    field_8 = 0;
    references = 0;
    *(COFFSYM **)field_0 = sym;
    *(unsigned *)(field_0 + 4) = index;
}

struct CCOFF {
    struct XEnumCOFFSymRO {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall Release();
        virtual long __stdcall Next(unsigned long, ICOFFSymRO **, unsigned long *);
    };
    char field_0[8];
    XEnumCOFFSymRO symbolsRO;                       // 0x8
};

COFFSYM *__fastcall CoffGetSym(unsigned context, unsigned *index);

// @ 0x1017b230 open 59% frame: the __try frame is 0x18 where the original's is 0x10 and uses SEH_prolog4 with a named scope table, so the prologue and the filter block differ; the COM interface lookup and recycled-object construction also allocate registers differently
long __stdcall CCOFF::XEnumCOFFSymRO::Next(unsigned long celt, ICOFFSymRO **ppSym, unsigned long *pulFetched)
{
    *pulFetched = 0;
    *ppSym = 0;
    long result = 0;
    __try {
        while (*pulFetched < celt) {
            if (!(g_103fa9c4 & 1)) {
                g_103fa9c4 |= 1;
                g_10304034 = 0;
            }
            unsigned index;
            COFFSYM *sym = CoffGetSym(g_10304034, &index);
            if (!sym)
                break;
            CCOFFSym *s = (CCOFFSym *)AllocateRecycled<CCOFFSym>(RecycleData[2]);
            new ((void *)s) CCOFFSym(sym, index);
            if (!s) {
                result = 0x8007000e;
                break;
            }
            void *iface = 0;
            for (int i = 0; _CCOFFSym_interfaceEntries[i].iid; i++) {
                if (memcmp(&GUID_cbdfd0d1_b21f_11d1_a71b_0060083e8c78, _CCOFFSym_interfaceEntries[i].iid, 0x10) == 0) {
                    iface = (char *)s + g_10005df8[i];
                    break;
                }
            }
            if (!iface) {
                if (memcmp(&GUID_cbdfd0d1_b21f_11d1_a71b_0060083e8c78, &IID_IUnknown, 0x10) == 0)
                    iface = (char *)s + 0x14;
            }
            InterlockedIncrement(&s->references);
            ((void **)*ppSym)[*pulFetched] = iface;
            (*pulFetched)++;
        }
    } __except (ComExceptFilter(GetExceptionInformation())) {
        result = 0x80004004;
    }
    return result;
}



