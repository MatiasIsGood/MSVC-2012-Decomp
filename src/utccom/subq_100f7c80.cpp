// @ 0x100f7c80 open 74%
// CC2::XObjHandler6::IObjFileForFile from utccom.obj: opens an IL object (kind 0) or an
// MSIL exe (kind 2) and returns the IObjFile2, cached in the CC2 object.
// Shape from the 2005 source (c2/utccom.c), offsets from the 2012 listing.
#include "pool.h"
#include <excpt.h>

struct IObjFile2;
struct _EXCEPTION_POINTERS;

struct GUID_ {
    unsigned long Data1;
    unsigned short Data2, Data3;
    unsigned char Data4[8];
};

enum __MIDL___MIDL_itf_objint_0000_0000_0002 { OBJ_KIND_0 = 0, OBJ_KIND_2 = 2 };

class CC2 {
public:
    unsigned module;               // 0x00
    int field_4;                   // 0x04
    IObjFile2 *objfile2;           // 0x08
    char field_c[8];
    class XObjHandler6 {
    public:
        virtual long __stdcall IObjFileForFile(unsigned short *name, unsigned short fl,
            unsigned long a, unsigned long b, unsigned __int64 tk,
            __MIDL___MIDL_itf_objint_0000_0000_0002 kind, IObjFile2 **ppFile);
    };
};

extern int ResetForEachObj;
extern int AbortInProgress;
extern int NoResetArgc;
extern int Argc;
extern char *NoResetArgv;
extern char *Argv;
extern const GUID_ GUID_f50e9475_9cf9_4cb2_b082_a1b18461128e;

void LtcgUnmapAllFiles();
void LtcgResetPCHContainer();
void DoAtExitFuncs();
void realfreefreedpools();
void DllInitLtcg();
void MscProcessSwitches();
void ModSaveLtcgModule();
unsigned LtcgProcessIlObj(unsigned short *name, unsigned long b, unsigned long a, unsigned __int64 tk);
unsigned LtcgProcessMSIlExe(unsigned short *name, int, int, unsigned __int64 tk, int);
void TkHashAdd(unsigned __int64 tk, void *mod);
void ExitPass(int);
int ComExceptFilter(unsigned code, _EXCEPTION_POINTERS *info);

typedef long (__stdcall *QueryFn)(void *, const GUID_ *, void **);

long __stdcall CC2::XObjHandler6::IObjFileForFile(unsigned short *name, unsigned short fl,
    unsigned long a, unsigned long b, unsigned __int64 tk,
    __MIDL___MIDL_itf_objint_0000_0000_0002 kind, IObjFile2 **ppFile)
{
    CC2 *c = (CC2 *)((char *)this - 0x14);
    unsigned mod;
    volatile unsigned long xc_;
    void *xi_;

    if (ResetForEachObj) {
        LtcgUnmapAllFiles();
        LtcgResetPCHContainer();
        DoAtExitFuncs();
        realfreefreedpools();
        DllInitLtcg();
        Argc = NoResetArgc + 1;
        Argv = NoResetArgv - 4;
        MscProcessSwitches();
        ModSaveLtcgModule();
    }
    if (!c->objfile2) {
        long hr = ((QueryFn *)*(void **)((char *)c + 0x14))[0]((char *)c + 0x14,
            &GUID_f50e9475_9cf9_4cb2_b082_a1b18461128e, (void **)ppFile);
        if (hr < 0)
            return hr;
        c->objfile2 = *ppFile;
    } else
        *ppFile = c->objfile2;
    __try {
        if (tk != 0) {
            if (kind == 0)
                mod = LtcgProcessIlObj(name, b, a, tk);
            else if (kind == 2)
                mod = LtcgProcessMSIlExe(name, 0, 0, tk, 0);
            else
                return 0x80004001;
            if (AbortInProgress)
                ExitPass(0x80);
            TkHashAdd(tk, (void *)mod);
            c->module = mod;
        }
        return 0;
    }
    __except (ComExceptFilter(xc_ = GetExceptionCode(),
        (_EXCEPTION_POINTERS *)(xi_ = GetExceptionInformation()))) {
        return 0x80004004;
    }
}
