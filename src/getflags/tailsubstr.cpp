// build: /Zc:wchar_t-
// Whether a string ends with a shorter one.
#include <string.h>
#pragma intrinsic(wcslen)
// @ 0x101edc80 exact
int tailsubstr(const unsigned short *tail, const unsigned short *text, int)
{
    const unsigned short *p = tail;
    unsigned length = wcslen(tail);
    if (length == 0 || length >= wcslen(text))
        return 0;
    while (p[1])
        p++;
    const unsigned short *q = text;
    while (q[1])
        q++;
    while (*q == *p) {
        if (p == tail)
            return 1;
        p--;
        q--;
    }
    return 0;
}
