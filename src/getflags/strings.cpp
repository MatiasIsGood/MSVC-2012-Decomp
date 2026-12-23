// Wide-string helpers used while parsing command-line flags.
typedef unsigned short WChar;

// @ 0x101edc20 forced copyprop L10#1 off
int __fastcall tailmatch(const WChar *a, const WChar *b, int)
{
    int result = 0;
    const WChar *pb = b;
    const WChar *next = a + 1;
    if (!*next)
        return 1;
    const WChar *pa;
    do {
        pa = next;
        next = pa + 1;
    } while (*next);
    while (pb[1])
        ++pb;
    while (*pb == *pa) {
        --pb;
        --pa;
    }
    if (pa == a && pb >= b)
        result = 1;
    return result;
}

// @ 0x101edc80 open regalloc: the original compares the sentinel from a stack local, the build propagates zero
int __fastcall tailsubstr(const WChar *a, const WChar *b, int)
{
    WChar zero = 0;
    int result = 0;
    const WChar *ebx = a;
    WChar *p = (WChar *)a;
    const WChar *aend = a + 1;
    WChar ch = *p++;
    while (ch != zero)
        ch = *p++;
    int la = (int)(p - aend);
    if (la == 0)
        return 0;
    WChar *q = (WChar *)b;
    const WChar *bend = b + 1;
    ch = *q++;
    while (ch != zero)
        ch = *q++;
    int lb = (int)(q - bend);
    if (la >= lb)
        return 0;
    const WChar *ea = a + 1;
    while (*ea) ++ea;
    const WChar *eb = b + 1;
    while (*eb) ++eb;
    const WChar *pa = ea, *pb = eb;
    if (*pa != *pb)
        return 0;
    int diff = (int)((char *)pb - (char *)pa);
    for (;;) {
        if (pa == ebx) { result = 1; break; }
        --pa;
        if (*pa != *(WChar *)((char *)pa + diff)) { result = 0; break; }
    }
    return result;
}
