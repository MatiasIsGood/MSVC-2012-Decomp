// build: /Zc:wchar_t-
// Read a command-line number. Retain the original text for diagnostics.
#include <errno.h>
#include <stdlib.h>

// Use the individual CRT imports. The wide-character macros call iswctype instead.
extern "C" __declspec(dllimport) int __cdecl iswspace(unsigned short);
extern "C" __declspec(dllimport) int __cdecl iswdigit(unsigned short);

__declspec(noreturn) void __cdecl fatal(int, ...);

// @ 0x100f9920 forced 0,2,3,6,7,8,1,4,5
int getnumber(const wchar_t *text)
{
    const wchar_t *p = text;
    while (iswspace(*p))
        ++p;
    if (!iswdigit(*p) && *p != L'-')
        fatal(0x31, text);

    wchar_t *end;
    errno = 0;
    long value = wcstol(p, &end, 0);
    if (errno == ERANGE || *end)
        fatal(0x31, text);
    return value;
}
