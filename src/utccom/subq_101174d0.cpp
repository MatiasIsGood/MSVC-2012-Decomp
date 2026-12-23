// build: /GS
// @ 0x101174d0 open 88% other: the SEH table push is a reloc to a local symbol here (shown as 0) where the original pushes g_102e1338; block order differs
// CC2::XEnumPublics::Next: wraps up to `celt` LTCG symbols as CPublicSym COM objects.
#include <excpt.h>

struct _EXCEPTION_POINTERS;
struct IPublicSym;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern int g_10304a2c;              // AbortInProgress
extern "C" void __fastcall ExitPass(unsigned long);
extern "C" void *__fastcall LtcgGetNextSym(void *module);
extern const _GUID GUID_18851ad0_910f_11d1_a712_0060083e8c78;

class CPublicSym {
public:
    int ExternalQueryInterface(const _GUID *, void **);
    static void *__fastcall operator new(unsigned);
    void *sym;                      // +0
    unsigned refs;                  // +4
    struct XPublicSym {
        virtual long __stdcall QueryInterface(const _GUID *, void **) { return 0; }
    } iface;                        // +8
};

namespace CC2 {
class XEnumPublics {
public:
    virtual long __stdcall Next(unsigned long celt, IPublicSym **rgelt, unsigned long *fetched);
};
}

long __stdcall CC2::XEnumPublics::Next(unsigned long celt, IPublicSym **rgelt, unsigned long *fetched)
{
    __try {
        *fetched = 0;
        rgelt[0] = 0;
        while (*fetched < celt) {
            CPublicSym *s;
            void *iface;
            void *sym = LtcgGetNextSym(0);
            if (!sym) break;
            s = new CPublicSym;
            if (!s) return 0x8007000e;
            s->sym = 0;
            s->refs = 0;
            s->sym = sym;
            s->ExternalQueryInterface(&GUID_18851ad0_910f_11d1_a712_0060083e8c78, &iface);
            rgelt[*fetched] = (IPublicSym *)iface;
            ++*fetched;
        }
        if (g_10304a2c) ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}
