// @ 0x100f8c20 open 71% frame: the SEH scope table and trylevel state machine differ (SEH_prolog vs SEH_prolog4, no -2 restore); the first-run branch is inline here instead of out of line
// DoStartupInits from dll.obj (also in the 2005 compiler, dll.c 10cc2480): restore the back end's
// data/bss to their initial state and run the static initialiser table.
#include <excpt.h>

extern "C" void *__cdecl memcpy(void *, const void *, unsigned long);
extern "C" void *__cdecl memset(void *, int, unsigned long);
void *p2malloc(unsigned);

extern char BackendDataStart[];
extern char BackendDataEnd[];
extern char BackendBssStart[];
extern char BackendBssEnd[];
extern void *pInitDataOnHeap;
extern int DllFirstTime;
extern void (__cdecl *InitFuncStart[])();
extern void (__cdecl *InitFuncEnd[])();


int __fastcall DoStartupInits(void)
{
    void (__cdecl **p)();
    unsigned n;
    int failed = 0;
    int saved;

    if (DllFirstTime != 0) {                         // first run: save a copy of the initialised data
        n = (unsigned)(BackendDataEnd - BackendDataStart);
        pInitDataOnHeap = p2malloc(n);
        memcpy(pInitDataOnHeap, BackendDataStart, n);
    } else {                                        // later runs: put the saved data back, clear the bss
        n = (unsigned)(BackendDataEnd - BackendDataStart);
        memcpy(BackendDataStart, pInitDataOnHeap, n);
        memset(BackendBssStart, 0, (unsigned)(BackendBssEnd - BackendBssStart));
    }
    DllFirstTime = 0;
    for (p = InitFuncStart; p < InitFuncEnd; p++) {
        if (*p == 0)
            continue;
        __try {
            (*p)();
        } __except (failed = 1, EXCEPTION_CONTINUE_SEARCH) {
            failed = 1;
        }
    }
    return failed;
}
