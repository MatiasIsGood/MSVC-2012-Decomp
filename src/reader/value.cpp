// Reading scalar values from the front end's tree.
#include "fleet/reader_s073.h"
#include <cstring>

// @ 0x101e25b0 exact
int RdrTopStackIsCall(tagTUPSTACK *s)
{
    Tuple *t = s->top;
    return t != 0 && t->kind == 0xe;
}

// @ 0x101e2080 exact
int RdrMemcmpValue(char *a, char *b, unsigned n)
{
    int r = memcmp(a, b, n);
    if (r < 0) r = -1;
    if (r > 0) r = 1;
    return r;
}

// @ 0x101e1d70 forced reg _c$1 eax
unsigned RdrArgStringLength(Tuple *t)
{
    char *p = (char *)t->field_24;
    void *x = *(void **)(p + 4);
    int wide = *(int *)((char *)x + 0x68) == 2;
    char *s = *(char **)((char *)x + 0x37);
    s = *(char **)(s + 4);
    s = *(char **)(s + 0xe);
    if (!wide) {
        char c;
        char *start = s + 1;
        char *p = s;
        do { c = *p++; } while (c);
        return (unsigned)(p - start) + 1;
    } else {
        unsigned short *start = (unsigned short *)s + 1;
        unsigned short *w = (unsigned short *)s;
        do {} while (*w++);
        return (unsigned)(w - start) * 2 + 2;
    }
}
