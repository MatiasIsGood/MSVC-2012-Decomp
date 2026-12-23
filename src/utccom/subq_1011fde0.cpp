// build: /GS
// @ 0x1011fde0 open 75% other: the SEH table push is a local reloc, the iface vptr store is elided, and the block order differs
// CCOFFSym::XEnumAuxSym::Next from utccom.obj (also in the 2005 compiler, utccom.c 10cc60d0):
// next `celt` auxiliary records of the symbol, wrapped as ICOFFAuxSym COM objects.
#include <excpt.h>
#include <stdlib.h>

struct _EXCEPTION_POINTERS;
struct ICOFFAuxSym;
struct _GUID;

int __fastcall ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern const _GUID GUID_63c3815f_9ffa_48cd_8b2b_472e795fba94;

// The auxiliary-record cursor and its one-time setup flag.
extern int g_103fa9c8;
extern unsigned long g_103fa9cc;

void *__fastcall CoffGetNextAuxSym(unsigned long *cursor);

// Each class has a stack of five reusable objects in RecycleData.
struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];

template<class T> __forceinline void *AllocateRecycled(tagRECYCLEDATA &cache)
{
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(T));
}

class CCOFFAuxSym {
public:
    int ExternalQueryInterface(const _GUID *, void **);
    struct XCOFFAuxSym {
        virtual long __stdcall Length(unsigned long *);
    };
    void *aux;                  // +0
    unsigned refs;              // +4
    XCOFFAuxSym iface;          // +8
};

namespace CCOFFSym {
class XEnumAuxSym {
public:
    virtual long __stdcall Next(unsigned long celt, ICOFFAuxSym **rgelt, unsigned long *fetched);
};
}

long __stdcall CCOFFSym::XEnumAuxSym::Next(unsigned long celt, ICOFFAuxSym **rgelt,
                                          unsigned long *fetched)
{
    __try {
        *fetched = 0;
        rgelt[0] = 0;
        while (*fetched < celt) {
            CCOFFAuxSym *a;
            void *iface;
            void *aux;
            if (!(g_103fa9c8 & 1)) {
                g_103fa9c8 |= 1;
                g_103fa9cc = 0;
            }
            aux = CoffGetNextAuxSym(&g_103fa9cc);
            if (!aux) break;
            a = (CCOFFAuxSym *)AllocateRecycled<CCOFFAuxSym>(RecycleData[0]);
            if (!a) return 0x8007000e;
            a->iface = CCOFFAuxSym::XCOFFAuxSym();
            a->refs = 0;
            a->aux = aux;
            a->ExternalQueryInterface(&GUID_63c3815f_9ffa_48cd_8b2b_472e795fba94, &iface);
            rgelt[*fetched] = (ICOFFAuxSym *)iface;
            ++*fetched;
        }
        if (AbortInProgress) ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}
