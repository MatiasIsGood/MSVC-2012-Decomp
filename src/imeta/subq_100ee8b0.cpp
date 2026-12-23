// build: ltcg
// Parse a method signature header: calling convention, argument count, this flag and the return type
// (as a CORSIG, kind and size). From imeta.obj.
struct tagCILMETASCOPE;
struct tagCORSIG {
    unsigned long size;
    unsigned char data[1];
};

unsigned long CorSigUncompressData(const unsigned char *, unsigned long *);
unsigned long IMetaSkipSigModifier(const unsigned char *, unsigned long);
unsigned long IMetaSkipSubSignature(const unsigned char *, unsigned long);
unsigned long IMetaGetTypeSig(const unsigned char *, unsigned long, tagCORSIG **, int);
int IMetaConvertCorElemType(tagCILMETASCOPE *, const unsigned char *, unsigned long, unsigned *, unsigned *, int *);
unsigned long __fastcall sub_101ee7c0(unsigned);
__declspec(noreturn) void assert(const unsigned short *, int);
extern const unsigned short *g_1003a830;

// @ 0x100ee8b0 open 89% regalloc: cc spilled instead of kept in ebx (late ebx save), stack slots coalesced differently, profile block order
unsigned long __fastcall IMetaGetSigInfo(tagCILMETASCOPE *scope, const unsigned char *sig, unsigned long cb,
                                         unsigned int *pKind, unsigned int *pSize, tagCORSIG **pRet,
                                         unsigned int *pCC, int *pNArgs, int *pHasThis, int pool, int *pAlign)
{
    unsigned long cc = 0, np = 0, n;
    unsigned long pos, left;
    unsigned long hasThis;

    n = CorSigUncompressData(sig, &cc);
    if (n > cb)
        assert(g_1003a830, 0xd28);
    pos = n;
    left = cb - n;
    if (pCC != 0)
        *pCC = sub_101ee7c0(cc & 0xf);
    hasThis = (cc >> 5) & 1;
    if (pHasThis != 0)
        *pHasThis = hasThis;
    if (cc & 0x10) {                    // generic parameter count: skip
        unsigned long g = 0;
        n = CorSigUncompressData(sig + pos, &g);
        if (n > left)
            assert(g_1003a830, 0xd37);
        pos += n;
        left -= n;
    }
    if (cc == 0xa) {                    // LOCAL_SIG: skip the locals
        unsigned long cnt = 0;
        n = CorSigUncompressData(sig + pos, &cnt);
        if (n > left)
            assert(g_1003a830, 0xd40);
        pos += n;
        left -= n;
        while (cnt != 0) {
            unsigned long m, t;
            cnt--;
            m = IMetaSkipSigModifier(sig + pos, left);
            if (m > left)
                assert(g_1003a830, 0xd48);
            left -= m;
            t = IMetaSkipSubSignature(sig + pos + m, left);
            if (t > left)
                assert(g_1003a830, 0xd4d);
            pos += m + t;
            left -= t;
        }
        np = 0xffffffff;
    }
    n = CorSigUncompressData(sig + pos, &np);
    if (n > left)
        assert(g_1003a830, 0xd55);
    left -= n;
    pos += n;
    if (pNArgs != 0)
        *pNArgs = (int)np + (hasThis != 0);
    if (cc != 7) {                      // return type
        tagCORSIG *ret = 0;
        unsigned long t = IMetaGetTypeSig(sig + pos, left, &ret, pool);
        if (t > left)
            assert(g_1003a830, 0xd60);
        pos += t;
        if (pKind != 0 && pSize != 0)
            IMetaConvertCorElemType(scope, ret->data, ret->size, pKind, pSize, pAlign);
        if (pRet != 0)
            *pRet = ret;
    }
    return pos;
}
