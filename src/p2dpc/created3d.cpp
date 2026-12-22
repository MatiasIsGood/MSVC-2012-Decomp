#include "p2dpc.h"

extern "C" {
    __declspec(dllimport) void *__stdcall LoadLibraryW(const wchar_t *);
    __declspec(dllimport) void *__stdcall GetProcAddress(void *, const char *);
}
__declspec(noreturn) void __cdecl fatal(int, ...);

struct D3DCompilerHandle {
    void *hModule;
    void *compile;
    void *reflect;
};

template <int N, class T> T *__fastcall Allocate();

struct InitD3DCompilerHandle {
    static D3DCompilerHandle *__fastcall create_new_value();
};

// @ 0x1023af70 forced 0,1,2,3,4,5,6,7
D3DCompilerHandle *__fastcall InitD3DCompilerHandle::create_new_value()
{
    D3DCompilerHandle *h = Allocate<5, D3DCompilerHandle>();
    const wchar_t *libName = L"D3DCompiler_46.dll";
    h->hModule = LoadLibraryW(libName);
    if (!h->hModule)
        fatal(0x6c, libName);
    h->compile = GetProcAddress(h->hModule, "D3DCompile");
    if (!h->compile)
        fatal(0x6d, L"D3DCompile", libName);
    h->reflect = GetProcAddress(h->hModule, "D3DReflect");
    if (!h->reflect)
        fatal(0x6d, L"D3DReflect", libName);
    return h;
}
