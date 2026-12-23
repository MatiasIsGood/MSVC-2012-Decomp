// @ 0x100eeaa0 open 95%
// build: /Zc:wchar_t-
#include "imeta.h"

CorElementType IMetaPeekElementType(const unsigned char *, unsigned long, unsigned long *);
unsigned long CorSigUncompressToken(const unsigned char *, unsigned *);
unsigned long __fastcall IMetaSkipSubSignature(const unsigned char *, unsigned long);

unsigned long __fastcall IMetaSkipSubSignature(const unsigned char *sig, unsigned long cb)
{
    unsigned long val;
    int et;
    unsigned long pos, k;

    et = IMetaPeekElementType(sig, cb, &val);
    pos = val;
    pos += CorSigUncompressData(sig + pos, &val);
    if (pos > cb)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x927);
    if (et < 0xf || et == 0x18 || et == 0x19 || et == 0x16 || et == 0x1c) {
        // primitive types: nothing follows
    } else if (et > 0x15) {
        if (et == 0x1b) {                                   // FNPTR: a method signature
            pos += CorSigUncompressData(sig + pos, &val);   // calling convention
            pos += CorSigUncompressData(sig + pos, &val);   // parameter count
            pos += IMetaSkipSubSignature(sig + pos, cb - pos);
            for (k = val; k != 0; k--)
                pos += IMetaSkipSubSignature(sig + pos, cb - pos);
        } else if (et == 0x1d) {                             // SZARRAY: one more type
            pos += IMetaSkipSubSignature(sig + pos, cb - pos);
        } else if (et == 0x1e) {                             // MVAR: a number
            pos += CorSigUncompressSignedInt(sig + pos, (int *)&val);
        } else {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x932);
        }
    } else if (et == 0x15) {                                 // GENERICINST: type, count, args
        pos += IMetaSkipSubSignature(sig + pos, cb - pos);
        pos += CorSigUncompressData(sig + pos, &val);
        for (k = val; k != 0; k--)
            pos += IMetaSkipSubSignature(sig + pos, cb - pos);
    } else if (et <= 0x10) {                                 // PTR, BYREF: one more type
        pos += IMetaSkipSubSignature(sig + pos, cb - pos);
    } else if (et <= 0x12) {                                 // VALUETYPE, CLASS: a token
        pos += CorSigUncompressToken(sig + pos, (unsigned *)&val);
    } else if (et == 0x13) {                                 // VAR: a number
        pos += CorSigUncompressSignedInt(sig + pos, (int *)&val);
    } else if (et == 0x14) {                                 // ARRAY: type, rank, sizes, bounds
        pos += IMetaSkipSubSignature(sig + pos, cb - pos);
        pos += CorSigUncompressData(sig + pos, &val);        // rank
        if (val == 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x962);
        pos += CorSigUncompressData(sig + pos, &val);        // number of sizes
        for (k = val; k != 0; k--)
            pos += CorSigUncompressData(sig + pos, &val);
        pos += CorSigUncompressData(sig + pos, &val);        // number of lower bounds
        for (k = val; k != 0; k--)
            pos += CorSigUncompressSignedInt(sig + pos, (int *)&val);
    } else {
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x927);
    }
    if (pos > cb)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x991);
    return pos;
}
