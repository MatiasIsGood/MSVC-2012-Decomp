// build: /GS /Zc:wchar_t-
// Converts one compressed signature to its managed form and copies it out.
#include "metadata.h"

unsigned long __fastcall IMetaConvertToManagedType(const unsigned char *sig, unsigned long *used,
                                                   unsigned long cb, unsigned char *out);

// @ 0x100ee9e0 open 85%
unsigned long __fastcall IMetaGetManagedSignature(const unsigned char *sig, unsigned long cb, unsigned char *out)
{
    unsigned long value = 0;
    unsigned long count = 0;
    unsigned long n = CorSigUncompressData(sig, &value);
    int convention = value & 0xf;
    if (convention) {
        if (convention <= 4)
            value &= 0xf0;
    }
    unsigned long written = CorSigCompressData(value, out);
    value = n + CorSigUncompressData(sig + n, &count);
    VERIFY_AT(0xd0b, value <= cb);
    written += CorSigCompressData(count, out + written);
    written += IMetaConvertToManagedType(sig, &value, cb, out + written);
    for (unsigned long i = count; i; --i)
        written += IMetaConvertToManagedType(sig, &value, cb, out + written);
    VERIFY_AT(0xd17, value == cb);
    return written;
}
