// build: /Zc:wchar_t-
#include "imeta.h"

unsigned long IMetaSkipSigModifier(const unsigned char *, unsigned long);

// @ 0x100eeba0 forced 0,2/1; reg total edi
CorElementType IMetaPeekElementType(const unsigned char *sig, unsigned long length, unsigned long *offset)
{
    unsigned long type = 0;
    unsigned long consumed = IMetaSkipSigModifier(sig, length);
    *offset = consumed;
    unsigned long size = CorSigUncompressData(sig + consumed, &type);
    unsigned long total = consumed + size;
    __assume(total - size == consumed); // Give the sum its own register before the comparison.
    if (total > length)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x91a);
    return (CorElementType)type;
}
