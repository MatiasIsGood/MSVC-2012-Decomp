// @ 0x100f8bc0 open 86%
// build: /GS
// Invoking a compiler pass over wide character arguments (dll.obj); the pass runs in a
// __try whose handler reads the abort code out of the raised exception.
#include <excpt.h>

struct HINSTANCE__;

struct _EXCEPTION_RECORD {
    unsigned long ExceptionCode;                  // 0x00
    unsigned long ExceptionFlags;                 // 0x04
    struct _EXCEPTION_RECORD *ExceptionRecord;     // 0x08
    void *ExceptionAddress;                       // 0x0c
    unsigned long NumberParameters;               // 0x10
    unsigned long ExceptionInformation[1];        // 0x14
};
struct _EXCEPTION_POINTERS {
    struct _EXCEPTION_RECORD *ExceptionRecord;     // 0x00
    void *ContextRecord;                          // 0x04
};

extern HINSTANCE__ *UIHandle;
extern void *g_102e0998;
extern const unsigned short g_10027a10[42];       // f:\dd\vctools\compiler\utc\src\p2\dll.cpp
extern "C" void __stdcall SEH_prolog4(unsigned long, void *);
extern "C" void __stdcall SEH_epilog4();
extern int DoStartupInits();
extern "C" long context_main(void *, unsigned long);
extern "C" __declspec(noreturn) void assert(const unsigned short *, int);

extern "C" long __stdcall InvokeCompilerPassW(int hInst, unsigned short **wargv, unsigned char fClosePdb, int *pUIHandle)
{
    int rc = DoStartupInits();
    UIHandle = (HINSTANCE__ *)*pUIHandle;
    if (rc == 0) {
        _EXCEPTION_POINTERS *ep;
        __try {
            rc = context_main((void *)hInst, (unsigned long)wargv);
        } __except (ep = GetExceptionInformation(),
                    GetExceptionCode() == 0xe06d5032 ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
            if (ep->ExceptionRecord->NumberParameters != 1)
                assert(g_10027a10, 0x16c);
            rc = *(long *)ep->ExceptionRecord->ExceptionInformation[0];
        }
        if (*pUIHandle == 0)
            *pUIHandle = (int)UIHandle;
    }
    return rc;
}
