#include "fleet/p2dpc_s016.h"

// getmem(unsigned pool, unsigned size) is declared in pool.h
__declspec(noreturn) void __cdecl fatal(int code, ...);

extern "C" __declspec(dllimport) void *__stdcall LoadLibraryW(const wchar_t *name);
extern "C" __declspec(dllimport) void *__stdcall GetProcAddress(void *lib, const char *name);

struct DpcmiHandle {
    void *library;                              // 0
    void *proc;                                 // 4
};

struct InitDpcmiHandle {
    static DpcmiHandle *__fastcall create_new_value();
};

// @ 0x1023afe0 forced 0,1,2,3,4
DpcmiHandle *InitDpcmiHandle::create_new_value()
{
    DpcmiHandle *h = (DpcmiHandle *)getmem(5, 8); // pool 5, 8 bytes
    h->library = LoadLibraryW(L"dpcmi.dll");
    if (!h->library)
        fatal(0x6c, L"dpcmi.dll");
    h->proc = GetProcAddress(h->library, "Get");
    if (!h->proc)
        fatal(0x6d, L"DPCMI", L"dpcmi.dll");
    return h;
}
