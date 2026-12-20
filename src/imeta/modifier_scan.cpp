// build: /Zc:wchar_t-
#include "imeta.h"

unsigned long CorSigUncompressToken(const unsigned char *, unsigned *);
enum { Modifier = 0x40, Pinned = 0x45 };

// @ 0x100ee120 open 98% layout: with size in EDI and n in EBX the first iteration still jumps past mov ecx,esi.
int IMetaFindPinnedInSigModifier(const unsigned char *sig, unsigned long size,
                                const unsigned char **pinned, unsigned long *length)
{
    unsigned long n;
    for (;;) {
        unsigned long kind = 0;
        n = CorSigUncompressData(sig, &kind);
        if (kind == Pinned)
            break;
        if (kind & Modifier) {
            if (n > size)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x8de);
            size -= n;
            sig += n;
        } else if (kind == ELEMENT_TYPE_CMOD_OPT || kind == ELEMENT_TYPE_CMOD_REQD) {
            unsigned long bytes = n + CorSigUncompressToken(sig + n, (unsigned *)&kind);
            if (bytes > size)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x8eb);
            size -= bytes;
            sig += bytes;
        } else
            return 0;
    }
    if (pinned)
        *pinned = sig;
    if (length)
        *length = n;
    return 1;
}

// @ 0x100eecb0 forced 0,5,6,7,11,8,10/1,4,2,9,3
unsigned long IMetaSkipSigModifier(const unsigned char *sig, unsigned long size)
{
    unsigned long kind = 0;
    unsigned long n = CorSigUncompressData(sig, &kind);
    if (kind & Modifier) {
        if (n > size)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x8fd);
        return n + IMetaSkipSigModifier(sig + n, size - n);
    }
    if (kind == ELEMENT_TYPE_CMOD_OPT || kind == ELEMENT_TYPE_CMOD_REQD) {
        unsigned long bytes = n + CorSigUncompressToken(sig + n, (unsigned *)&kind);
        if (bytes > size)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x90c);
        return bytes + IMetaSkipSigModifier(sig + bytes, size - bytes);
    }
    return 0;
}
