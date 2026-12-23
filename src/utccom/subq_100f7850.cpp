// @ 0x100f7850 open 71% layout: the scope table is folded into g_102e1378 in the original; the Argc/Argv double stores and vtable stores inline differently
// build: /GS
// CC2::XObjHandler6::Init from utccom.obj: makes the CCOFF view, remembers the host
// and the command line (copied unless this is the first use), and processes the switches.
// Shape from the 2005 source (c2/utccom.c), names and offsets from the 2012 listing.
#include "pool.h"
#include <excpt.h>

struct _EXCEPTION_POINTERS;
struct IUnknown;

// The COFF COM object: a reference count, then one embedded interface object per
// vtable stored in Init (XEnumContrib, XEnumCOFFSymRO, XEnumCOFFSymRW,
// XCOFFSymTabRO, XCOFFSymTabRW at 0x04, 0x08, 0x0c, 0x10, 0x14).
class CCOFF {
public:
    class XEnumContrib { public: XEnumContrib() { } virtual long __stdcall Next(); };
    class XEnumCOFFSymRO { public: XEnumCOFFSymRO() { } virtual long __stdcall Next(); };
    class XEnumCOFFSymRW { public: XEnumCOFFSymRW() { } virtual long __stdcall Next(); };
    class XCOFFSymTabRO { public: XCOFFSymTabRO() { } virtual long __stdcall Next(); };
    class XCOFFSymTabRW { public: XCOFFSymTabRW() { } virtual long __stdcall Next(); };

    static void *__fastcall operator new(unsigned size);
    __forceinline CCOFF() throw() : refs(1) { }

    int refs;                       // 0x00
    XEnumContrib vt0;               // 0x04
    XEnumCOFFSymRO vt1;             // 0x08
    XEnumCOFFSymRW vt2;             // 0x0c
    XCOFFSymTabRO vt3;              // 0x10
    XCOFFSymTabRW vt4;              // 0x14
};

class CC2 {
public:
    unsigned module;               // 0x00
    CCOFF *coff;                   // 0x04
    int field_8;                   // 0x08
    char field_c[8];
    class XObjHandler6 {
    public:
        virtual long __stdcall Init(IUnknown *host, int ltcg, int argc, unsigned short **argv);
    };
};

extern int ResetForEachObj;
extern int AbortInProgress;
extern int NoResetArgc;
extern int Argc;
extern char *NoResetArgv;
extern char *Argv;
extern IUnknown *pLinkerIUnknown;

void MscProcessSwitches();
void ModSaveLtcgModule();
void ExitPass(int);
int ComExceptFilter(unsigned code, _EXCEPTION_POINTERS *info);
char *__fastcall p2malloc(unsigned size);
unsigned short *__fastcall p2wcsdup(const unsigned short *str);
char *__fastcall getmem(unsigned pool, unsigned size);

// The pool allocator in front: it never reads the size c2 passes.
__declspec(noinline) void *__fastcall CCOFF::operator new(unsigned size)
{
    return getmem(4, 0x18);
}

long __stdcall CC2::XObjHandler6::Init(IUnknown *host, int ltcg, int argc, unsigned short **argv)
{
    CCOFF *co = new CCOFF;
    int i;
    volatile unsigned long xc_;
    void *xi_;

    ((CC2 *)((char *)this - 0x14))->coff = co;
    if (!co)
        return (long)0x8007000e;
    pLinkerIUnknown = host;
    ResetForEachObj = (ltcg != 0);
    xc_ = 0;
    Argc = argc + 1;
    Argv = (char *)argv - 4;
    NoResetArgc = argc;
    if (argc) {
        NoResetArgv = (char *)p2malloc(argc * 4);
        for (i = 0; i < argc; i++)
            ((unsigned short **)NoResetArgv)[i] = p2wcsdup(argv[i]);
    }
    __try {
        MscProcessSwitches();
        ModSaveLtcgModule();
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    }
    __except (ComExceptFilter(xc_ = GetExceptionCode(),
        (_EXCEPTION_POINTERS *)(xi_ = GetExceptionInformation()))) {
        return (long)0x80004004;
    }
}
