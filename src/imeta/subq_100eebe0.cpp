// @ 0x100eebe0 open 82%
// IMetaConvertToManagedType: rewrites one metadata signature element into its
// managed form in `out`, advancing *pos. Returns the bytes written.

unsigned long IMetaSkipSigModifier(const unsigned char *, unsigned long);
unsigned long IMetaSkipSubSignature(const unsigned char *, unsigned long);
void *__cdecl memcpy(void *, const void *, unsigned);

unsigned long __fastcall IMetaConvertToManagedType(const unsigned char *sig, unsigned long *pos,
                                                   unsigned long len, unsigned char *out)
{
    unsigned long start = *pos;
    unsigned long at = start + IMetaSkipSigModifier(sig + start, len);
    unsigned char elem = sig[at];

    if ((elem >= 0xf && elem <= 0x10) || elem == 0x1d) {
        *out = elem;
        *pos = at + 1;
        return IMetaConvertToManagedType(sig, pos, len, out + 1) + 1;
    }
    if (elem == 0x14) {
        unsigned long n = IMetaSkipSubSignature(sig + at, len - at);
        unsigned long r;
        unsigned long count;

        *out = sig[at];
        *pos = at + 1;
        at++;
        r = IMetaConvertToManagedType(sig, &at, len, out + 1);
        count = n - 1 + (*pos - at);
        memcpy(out + r + 1, sig + at, count);
        *pos = at + count;
        return count + r + 1;
    }
    {
        unsigned long n = IMetaSkipSubSignature(sig + at, len - at);
        memcpy(out, sig + at, n);
        *pos = at + n;
        return n;
    }
}
