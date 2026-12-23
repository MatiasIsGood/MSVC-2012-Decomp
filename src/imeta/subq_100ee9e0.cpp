// @ 0x100ee9e0 open 78% regalloc: count/pos not coalesced into one slot, genCount kept in memory not edi, assert blocks inline instead of cold, masking range test folded to (x-1)<=3 78%
// IMetaGetManagedSignature from imeta.obj: rewrites a .NET metadata signature into its
// managed form in out; returns the number of bytes written. No 2005 source; the shape is
// read off the disassembly (it calls IMetaConvertToManagedType, subq_100eebe0.cpp).
#include <string.h>

unsigned long __fastcall CorSigUncompressData(const unsigned char *sig, unsigned long *data);
unsigned long __fastcall CorSigCompressData(unsigned long data, void *out);
unsigned long __fastcall IMetaConvertToManagedType(const unsigned char *sig, unsigned long *pos,
                                                   unsigned long len, unsigned char *out);
void assert(const unsigned short *file, int line);
extern unsigned short g_1003a830[];             // the file name passed to assert

unsigned long __fastcall IMetaGetManagedSignature(const unsigned char *sig, unsigned long len,
                                                  unsigned char *out)
{
    unsigned long count = 0;
    unsigned long genCount = 0;
    unsigned long pos = 0;

    unsigned long n = CorSigUncompressData(sig, &count);
    int callConv = (int)(count & 0xf);
    if (callConv > 0) {
        if (callConv <= 4)
            count &= 0xf0;                     // drop the calling convention, keep the flags
    }
    unsigned long written = CorSigCompressData(count, out);
    unsigned long genBytes = CorSigUncompressData(sig + n, &genCount);
    pos = n + genBytes;
    if (pos > len)
        assert(g_1003a830, 0xd0b);
    written += CorSigCompressData(genCount, out + written);
    written += IMetaConvertToManagedType(sig, &pos, len, out + written);
    while (genCount > 0) {
        written += IMetaConvertToManagedType(sig, &pos, len, out + written);
        --genCount;
    }
    if (pos != len)
        assert(g_1003a830, 0xd17);
    return written;
}
