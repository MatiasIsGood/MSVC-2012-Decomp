// @ 0x100eebe0 open 85% regalloc: len/pos/sig swapped in registers vs original (ebx holds len there), _pos temp slots differ, block layout profile-arranged 85%
// IMetaConvertToManagedType from imeta.obj: converts one .NET signature element at
// sig[*pos] into its managed form in out; returns the number of bytes written.
// No 2005 source for it; the shape below is read off the disassembly.
#include <string.h>

unsigned long __fastcall IMetaSkipSigModifier(const unsigned char *sig, unsigned long len);
unsigned long __fastcall IMetaSkipSubSignature(const unsigned char *sig, unsigned long len);

unsigned long __fastcall IMetaConvertToManagedType(const unsigned char *sig, unsigned long *pos,
                                                   unsigned long len, unsigned char *out)
{
    unsigned long start = *pos;
    unsigned long cur = start + IMetaSkipSigModifier(sig + start, len);
    *pos = cur;
    unsigned char elem = sig[cur];

    if ((elem >= 0xf && elem <= 0x10) || elem == 0x1d) {
        // PTR, BYREF or SZARRAY: the prefix byte, then the element type
        *out = elem;
        *pos = cur + 1;
        unsigned long ret = IMetaConvertToManagedType(sig, pos, len, out + 1);
        return ret + 1;
    }
    if (elem == 0x14) {
        // ARRAY: the prefix byte, the element type, then the shape
        unsigned long sub = IMetaSkipSubSignature(sig + cur, len - cur);
        *out = sig[cur];
        unsigned long p = cur + 1;
        *pos = p;
        unsigned long ret = IMetaConvertToManagedType(sig, pos, len, out + 1);
        unsigned long n = sub - 1 + (*pos - p);
        memcpy(out + ret + 1, sig + p, n);
        *pos = p + n;
        return n + ret + 1;
    }
    unsigned long n = IMetaSkipSubSignature(sig + cur, len - cur);
    memcpy(out, sig + cur, n);
    *pos = cur + n;
    return n;
}
