// build: /GS
// Two SEH-wrapped methods of utccom: where a contribution is written, and the section of an auxiliary symbol.
#include <excpt.h>

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern int g_10304a2c;              // AbortInProgress
extern "C" void __fastcall ExitPass(unsigned long);

struct CObjectContrib {
    struct XObjectContrib {
        virtual long __stdcall VirtualAddress(unsigned long *out);
    };
};

namespace CCOFFAuxSym {
struct XCOFFAuxSym {
    virtual long __stdcall ISection(int *out);
};
}

// Each interface is embedded at offset 8 of its object, after a pointer back to it; both stop the compiler when a
// cancel is in progress.
// @ 0x10199cb0 forced 0,2,6,1/3,4,5
long __stdcall CObjectContrib::XObjectContrib::VirtualAddress(unsigned long *out)
{
    char *self = (char *)this - 8;
    __try {
        char *owner = *(char **)self;
        *out = *(unsigned long *)(owner + 0x14);
        if (g_10304a2c)
            ExitPass(0x80);
        return 0;
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x1019aba0 forced 0,2,6,1/3,4,5
long __stdcall CCOFFAuxSym::XCOFFAuxSym::ISection(int *out)
{
    char *self = (char *)this - 8;
    __try {
        char *owner = *(char **)self;
        *out = *(int *)(owner + 4);
        if (g_10304a2c)
            ExitPass(0x80);
        return 0;
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}
