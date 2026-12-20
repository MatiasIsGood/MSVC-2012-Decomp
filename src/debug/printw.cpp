// Formatted debug print with a stack buffer.
// build: /GS
#include <stdarg.h>

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf_s(unsigned short *, unsigned int, unsigned int, unsigned short const *, ...);
extern "C" char *__fastcall getmem(unsigned, unsigned);
int __fastcall dbprint_help(unsigned short const *);

// @ 0x101c0710 open 91% schedule: the original keeps the security cookie at [ebp-8] and the size constant at 0x412
int __cdecl sub_101c0710(unsigned short *fmt, ...)
{
    unsigned short buf[0x803];
    unsigned short *p = fmt;
    unsigned short *out = buf;
    unsigned short *first = p + 1;
    while (*p++)
        ;
    unsigned int need = (unsigned int)((p - first) * 2 + 0x412);
    if (need > 0x800)
        out = (unsigned short *)getmem(8, need);
    va_list args;
    va_start(args, fmt);
    int n = _vsnwprintf_s(out, need, -1, fmt, args);
    (void)n;
    va_end(args);
    return dbprint_help(out);
}
