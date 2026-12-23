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
