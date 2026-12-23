// Formatted debug print with a stack buffer.
// build: /GS
#include <stdarg.h>
#include <string.h>
#pragma intrinsic(wcslen)

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf_s(unsigned short *, unsigned int, unsigned int, unsigned short const *, ...);
char *__fastcall getmem(unsigned, unsigned);
int sub_101c06d0(unsigned short const *); // dbprint_help: its public name says cdecl, the code passes the text in ecx

// @ 0x101c0710 forced frame align pad
int __cdecl dbprintw(unsigned short *const fmt, ...)
{
    unsigned short buf[0x800];
    unsigned short *out = buf;
    unsigned int need = wcslen((const wchar_t *)fmt) * 2 + 0x412;
    if (need > 0x800)
        out = (unsigned short *)getmem(8, need);
    va_list args;
    va_start(args, fmt);
    int n = _vsnwprintf_s(out, need, -1, fmt, args);
    (void)n;
    va_end(args);
    return sub_101c06d0(out);
}
