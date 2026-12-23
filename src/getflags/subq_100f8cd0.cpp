// @ 0x100f8cd0 open 88% layout: 267 of 295 bytes are a profile-moved cold block (hot path is the p==0 return); frame 0x10 vs 0xc and register picks also differ
// build: /Oi
// void __fastcall unconcat(WChar *p) from getflags.obj: split the wide command line
// into Argv entries; spaces split, double quotes group and are removed, \" is a
// literal quote. Logic from the 2005 reference source (same function there).
#include <intrin.h>
typedef unsigned short WChar;

extern WChar **Argv;
extern int Argc;
extern int g_1003a688;
extern void __fastcall assert(int, int);
extern char *__fastcall getmem(unsigned, unsigned);
extern "C" unsigned __cdecl wcslen(const WChar *);
extern "C" __declspec(dllimport) int __cdecl wcscpy_s(WChar *, unsigned, const WChar *);
WChar **__fastcall copyover();

void __fastcall unconcat(WChar *p)
{
    WChar **out;
    int inq = 0;
    WChar c;
    int q = 0;

    if (p == 0)
        return;
    out = copyover();
    c = *p;
    if (c == 0) {
        *out = 0;
        return;
    }
    for (;;) {
        WChar *w, *arg;
        inq = q;
        while (c == ' ')
            c = *++p;
        c = *p;
        if (c == 0)
            break;
        if (Argc >= 0x32) {
            assert(g_1003a688, 0x19d);
            __debugbreak();
        }
        Argc++;
        w = p;
        arg = p;
        do {
            if (c == ' ' && !inq) {
                if (*p != 0)
                    p++;
                break;
            }
            if (c == '"') {
                if (p[-1] == '\\') {
                    w[-1] = '"';
                } else {
                    inq = !inq;
                    q = inq;
                }
            } else {
                *w++ = c;
            }
            c = *++p;
        } while (c != 0);
        *w = 0;
        {
            unsigned n = wcslen(arg) + 1;
            WChar *d = (WChar *)getmem(4, n * 2);
            *out = d;
            wcscpy_s(d, n, arg);
        }
        out++;
        c = *p;
        if (c == 0) {
            *out = 0;
            return;
        }
    }
    *out = 0;
}
