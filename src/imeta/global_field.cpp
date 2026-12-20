// build: /GS /Oi /Zc:wchar_t-
#include <malloc.h>
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned, unsigned long, const char *, int, wchar_t *, int);
__declspec(noreturn) void assert(const unsigned short *, int);
struct MetadataEmit {
    struct Methods {
        void *field_0[39];
        long (__stdcall *DefineField)(MetadataEmit *, unsigned, const wchar_t *, unsigned,
            unsigned char *, int, unsigned, const void *, unsigned, unsigned long *);
    } *methods;
};
struct tagCILMETASCOPE {
    char field_0[0x1c];
    MetadataEmit *emit;
};

// @ 0x100ee810 forced 0,1,2,5,6,7,9,8/3,4
unsigned long IMetaMakeGlobal(tagCILMETASCOPE *scope, const char *name,
                              unsigned char *sig, int size, int isPrivate)
{
    int length = strlen(name) + 1;
    wchar_t *wide = (wchar_t *)_alloca(length * sizeof(wchar_t));
    if (MultiByteToWideChar(65001, 0, name, -1, wide, length) < 0)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x215);
    unsigned flags = 0x110;
    if (!isPrivate)
        flags |= 6;
    unsigned long token;
    MetadataEmit *emit = scope->emit;
    if (emit->methods->DefineField(emit, 0, wide, flags, sig, size, 0, 0, 0, &token) < 0)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x223);
    return token;
}
