// build: /GS /Zc:wchar_t- /Oi
// IL-map file opening (ioin.obj).
#include <string.h>
#include <wchar.h>

struct tagILMAP {
    char *base;             // 0x00 the mapped file
    char *field_4;          // 0x04 the same mapping
    unsigned int field_8;   // 0x08 set by FMapFile
};

extern "C" const unsigned short g_1001a6b8[];
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
__declspec(dllimport) int __cdecl wcscpy_s(unsigned short *, unsigned int, const unsigned short *);
__declspec(dllimport) int __cdecl wcscat_s(unsigned short *, unsigned int, const unsigned short *);
char *__fastcall FMapFile(unsigned short *name, unsigned int *out, unsigned int a, unsigned int b);
