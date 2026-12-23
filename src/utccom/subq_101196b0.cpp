// build: /GS
// @ 0x101196b0 open 88% regalloc: the SEH table push is a local-symbol reloc here (shown as 0) where the original pushes g_102e12d8, and the operator new size setup differs; block order differs
// CC2::XCOFFObj::GetContribForISec: the COFF contribution of a section, wrapped as a COM object.
#include <excpt.h>
#include "coffemit.h"

struct _EXCEPTION_POINTERS;
struct IObjectContrib;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern int g_10304a2c;              // AbortInProgress
extern "C" void __fastcall ExitPass(unsigned long);
extern const _GUID GUID_a461e470_911e_11d1_a712_0060083e8c78;

extern BTree<10, tagCOFF_PHYSSECT> *g_103e6fe0;   // the section tree

class CObjectContrib {
public:
    int ExternalQueryInterface(const _GUID *, void **);
    static void *__fastcall operator new(unsigned);
    void *contrib;                  // +0
    unsigned refs;                  // +4
    struct XObjectContrib {
        virtual long __stdcall GetContribForISec(unsigned long, IObjectContrib **) { return 0; }
    } iface;                        // +8
};

namespace CC2 {
class XCOFFObj {
public:
    virtual long __stdcall GetContribForISec(unsigned long isec, IObjectContrib **pp);
};
}

long __stdcall CC2::XCOFFObj::GetContribForISec(unsigned long isec, IObjectContrib **pp)
{
    __try {
        void *contrib = g_103e6fe0->Find(isec);
        if (!contrib) return 0x80004005;
        CObjectContrib *o = new CObjectContrib;
        if (!o) return 0x8007000e;
        o->refs = 0;
        o->contrib = contrib;
        void *iface;
        o->ExternalQueryInterface(&GUID_a461e470_911e_11d1_a712_0060083e8c78, &iface);
        *pp = (IObjectContrib *)iface;
        if (g_10304a2c) ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}
