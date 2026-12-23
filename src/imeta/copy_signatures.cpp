// build: /GS /Zc:wchar_t-
// Copying signatures from one metadata scope to another (imeta.obj). *used counts the bytes written so far.
#include "metadata.h"

unsigned long IMetaCopySigToken(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                                const unsigned char *out, unsigned long size, unsigned long *used);
unsigned long IMetaCopyTypeSig(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                               const unsigned char *out, unsigned long size, unsigned long *used);

// @ 0x101eeb70 exact
unsigned long IMetaCopySigModifier(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                                   const unsigned char *out, unsigned long size, unsigned long *used)
{
    unsigned long data = 0;
    unsigned long n = CorSigUncompressData(sig, &data);
    if (data & 0x40) {
        unsigned long at = *used;
        memcpy((void *)(out + at), sig, n);
        *used = at + n;
        VERIFY_AT(0xab9, n <= size);
        return IMetaCopySigModifier(to, from, sig + n, out, size - n, used) + n;
    }
    if (data == ELEMENT_TYPE_CMOD_REQD || data == ELEMENT_TYPE_CMOD_OPT) {
        unsigned long at = *used;
        memcpy((void *)(out + at), sig, n);
        *used = at + n;
        n += IMetaCopySigToken(to, from, sig + n, out, size - n, used);
        VERIFY_AT(0xacd, n <= size);
        return IMetaCopySigModifier(to, from, sig + n, out, size - n, used) + n;
    }
    return 0;
}

// @ 0x101ee860 open 97% regalloc: the original keeps the signature in esi, the size used in edi and the count in ebx, here ebx, esi and edi
unsigned long IMetaCopyElementType(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                                   const unsigned char *out, unsigned long size, unsigned long *used, CorElementType *type)
{
    unsigned long total = IMetaCopySigModifier(to, from, sig, out, size, used);
    sig += total;
    unsigned long n = CorSigUncompressData(sig, (unsigned long *)type);
    unsigned long at = *used;
    memcpy((void *)(out + at), sig, n);
    total += n;
    *used = at + n;
    VERIFY_AT(0xae5, total <= size);
    return total;
}

// @ 0x101eeae0 forced frame align pad
unsigned long IMetaCopySig(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                           const unsigned char **out, unsigned long size, unsigned long *used)
{
    unsigned char buffer[2000];
    VERIFY_AT(0xb9d, size <= 1000);
    *used = 0;
    VERIFY_AT(0xba3, IMetaCopyTypeSig(to, from, sig, buffer, size, used) == size);
    *out = (unsigned char *)getmem(8, *used);
    memcpy((void *)*out, buffer, *used);
    return size;
}

// @ 0x101ee8d0 open 93% regalloc: the original keeps the signature in esi and reads its size from the argument each time
unsigned long IMetaCopyMethodSig(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                                 const unsigned char **out, unsigned long size, unsigned long *used)
{
    unsigned char buffer[2000];
    unsigned long convention = 0;
    unsigned long count;
    VERIFY_AT(0xbb4, size <= 1000);
    *used = 0;
    unsigned long at = CorSigUncompressData(sig, &convention);
    count = CorSigCompressData(convention, buffer);
    *used = count;
    if (convention & 0x10) {                    // generic: the number of type parameters
        at += CorSigUncompressData(sig + at, &convention);
        *used = CorSigCompressData(convention, buffer + count) + count;
    }
    if (convention == 10) {                     // instantiation
        at += CorSigUncompressData(sig + at, &count);
        *used += CorSigCompressData(10, buffer + *used);
        while (count--)
            at += IMetaCopyTypeSig(to, from, sig + at, buffer, size - at, used);
    }
    at += CorSigUncompressData(sig + at, &count);
    *used += CorSigCompressData(convention, buffer + *used);
    if (convention != 7)                        // local variables have no return type
        at += IMetaCopyTypeSig(to, from, sig + at, buffer, size - at, used);
    for (; count; count--)
        at += IMetaCopyTypeSig(to, from, sig + at, buffer, size - at, used);
    VERIFY_AT(0xbe0, at == size);
    *out = (unsigned char *)getmem(8, *used);
    memcpy((void *)*out, buffer, *used);
    return size;
}
