// Main continuation: runs the real continuation under an SEH guard.
// The original's frame comes from SEH_prolog4, which is only used with the security cookie.
// build: /GS /Zc:wchar_t-
#include <excpt.h>

struct _EXCEPTION_POINTERS;
int ExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
__declspec(noreturn) void assert(const unsigned short *, int);

void __fastcall MainContReal(void);

// @ 0x100f8600 forced 0,4/1,2,3
void __fastcall MainCont(void)
{
    __try {
        MainContReal();
    }
    __except (ExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\main.c", 0x266);
    }
}
