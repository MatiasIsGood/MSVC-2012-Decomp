// The enumerators of utccom.obj that start over, under the guard every method that can throw has.
// The original's frame comes from SEH_prolog4, which is only used with the security cookie.
// build: /GS
#include <excpt.h>

struct _EXCEPTION_POINTERS;
struct tagSYMBOL;
struct tagMOD;

int __fastcall ComExceptFilter(unsigned long code, _EXCEPTION_POINTERS *info);
void *__fastcall CoffGetNextSection(int first);
void *__fastcall LtcgGetNextCOFFSym(int first, unsigned long *state);
tagSYMBOL *__fastcall LtcgGetNextSym(tagMOD *mod);
void *__fastcall LtcgGetNextCOFFAuxSym(unsigned long state);

extern volatile long AbortInProgress;                    // set when a pass is being abandoned
extern "C" void __fastcall ExitPass(unsigned long code);

namespace CCOFF {
struct XEnumContrib { virtual long __stdcall Reset(); };
struct XEnumCOFFSymRO { virtual long __stdcall Reset(); };
struct XEnumCOFFSymRW { virtual long __stdcall Reset(); };
}
namespace CC2 {
struct XEnumPublics { virtual long __stdcall Reset(); };
}
namespace CCOFFSym {
struct XEnumAuxSym { virtual long __stdcall Reset(); };
struct XCOFFSymRW { virtual long __stdcall ISym(unsigned long *out); };
}

// Back to the first contribution.
// @ 0x100f7350 forced 0,2,6,1/3,4,5
long __stdcall CCOFF::XEnumContrib::Reset()
{
    __try {
        CoffGetNextSection(1);
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

// Back to the first symbol.
// @ 0x100f7460 forced 0,2,6,1/3,4,5
long __stdcall CCOFF::XEnumCOFFSymRO::Reset()
{
    __try {
        LtcgGetNextCOFFSym(1, 0);
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

// The same, for the symbols a pass may write back. (It has no marker of its own: in the original it is the
// same code as the one above, at the same address.)
long __stdcall CCOFF::XEnumCOFFSymRW::Reset()
{
    __try {
        LtcgGetNextCOFFSym(1, 0);
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

// Back to the first public symbol of the module the enumerator belongs to.
// @ 0x100f81b0 forced 0,2,6,1/3,4,5
long __stdcall CC2::XEnumPublics::Reset()
{
    char *self = (char *)this - 0x18;
    __try {
        LtcgGetNextSym(*(tagMOD **)self);
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

// Back to the first auxiliary record of the symbol.
// @ 0x1011e200 forced 0,2,6,1/3,4,5
long __stdcall CCOFFSym::XEnumAuxSym::Reset()
{
    char *self = (char *)this - 0x18;
    __try {
        LtcgGetNextCOFFAuxSym(*(unsigned long *)(self + 0xc));
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

// Leaves the symbol's index in *out.
// @ 0x1018f500 forced 0,2,6,1/3,4,5
long __stdcall CCOFFSym::XCOFFSymRW::ISym(unsigned long *out)
{
    char *self = (char *)this - 0x18;
    *out = *(unsigned long *)(self + 0x4);
    __try {
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}
