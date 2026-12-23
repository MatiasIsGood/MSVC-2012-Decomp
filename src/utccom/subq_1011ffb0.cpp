// build: /GS /EHs-c-
// CCOFF::XEnumCOFFSymRW::Next (utccom.obj): hand out up to celt COFF symbols as RW views.
// The frame comes from SEH_prolog4 (__try/__except, see resets.cpp for the same object file).
#include <excpt.h>
#include <cstdlib>

struct _EXCEPTION_POINTERS;
struct _GUID;
struct ICOFFSymRW;

int __fastcall ComExceptFilter(unsigned long code, _EXCEPTION_POINTERS *info);
extern volatile long AbortInProgress;                    // set when a pass is being abandoned
extern "C" void __fastcall ExitPass(unsigned long code);
extern const _GUID GUID_b966f266_47c9_42ee_bf73_e8b006231883;

extern unsigned long g_10304034;                        // CoffCursor
extern int g_103fa9c4;
void *__fastcall CoffGetSym(unsigned long cursor, unsigned long *isym);

struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];

struct CCOFFSym {
    static void *operator new(unsigned);
    int ExternalQueryInterface(const _GUID *, void **);
    struct XEnumAuxSym {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall Release();
    };
    struct XCOFFSymRO {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    };
    struct XCOFFSymRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    };
    void *sym;                                          // 0x00
    unsigned long isym;                                 // 0x04
    int field_8;                                        // 0x08
    volatile long references;                           // 0x0c
    XEnumAuxSym aux;                                    // 0x10
    XCOFFSymRO symbolRO;                                // 0x14
    XCOFFSymRW symbolRW;                                // 0x18
    __forceinline CCOFFSym() : field_8(0), references(0) {}
};

namespace CCOFF {
struct XEnumCOFFSymRW {
    virtual long __stdcall QueryInterface(const _GUID &, void **);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall Next(unsigned long celt, ICOFFSymRW **rgelt, unsigned long *pceltFetched);
};
}

template<class T> __forceinline void *AllocateRecycled(tagRECYCLEDATA &cache)
{
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(T));
}

__forceinline void *CCOFFSym::operator new(unsigned)
{
    return AllocateRecycled<CCOFFSym>(RecycleData[2]);
}

// The cursor is initialised on first use.
__forceinline unsigned long CoffCursorValue()
{
    if (!(g_103fa9c4 & 1)) {
        g_103fa9c4 |= 1;
        g_10304034 = 0;
    }
    return g_10304034;
}

// @ 0x1011ffb0 open 77% regalloc: SEH frame 0x10 vs 0xc and the cursor/iface temporaries get other slots; vftable stores show as 0 here; block order profile-shuffled
long __stdcall CCOFF::XEnumCOFFSymRW::Next(unsigned long celt, ICOFFSymRW **rgelt,
                                          unsigned long *pceltFetched)
{
    unsigned long isym;
    __try {
        *pceltFetched = 0;
        rgelt[0] = 0;
        for (;;) {
            void *sym;
            CCOFFSym *s;
            void *iface;
            if (*pceltFetched >= celt || (sym = CoffGetSym(CoffCursorValue(), &isym)) == 0) {
                if (AbortInProgress)
                    ExitPass(0x80);
                return 0;
            }
            s = new CCOFFSym;
            if (!s)
                break;
            s->sym = sym;
            s->isym = isym;
            s->ExternalQueryInterface(&GUID_b966f266_47c9_42ee_bf73_e8b006231883, &iface);
            rgelt[*pceltFetched] = (ICOFFSymRW *)iface;
            ++*pceltFetched;
        }
        return (long)0x8007000e;
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

