// oograph.obj: the parent token of a generic-instance typespec.
struct IMetaDataImport2;
struct IMDIVtbl {
    char pad_0[0x30];
    long (__stdcall *GetTypeDefProps)(IMetaDataImport2 *, unsigned, unsigned short *, unsigned long,
                                      unsigned long *, unsigned long *, unsigned *);
    char pad_34[0xb0 - 0x34];
    long (__stdcall *GetTypeSpecFromToken)(IMetaDataImport2 *, unsigned,
                                           const unsigned char **, unsigned long *);
};
struct IMDI2 { IMDIVtbl *vtbl; };

enum CorElementType { ELEMENT_TYPE_GENERICINST = 0x15 };

CorElementType IMetaPeekElementType(const unsigned char *sig, unsigned long cb, unsigned long *pOff);
unsigned long CorSigUncompressToken(const unsigned char *p, unsigned int *pOut);
__declspec(noreturn) void assert(const unsigned short *file, int line);
extern const unsigned short g_1003abb0[];

// @ 0x1013d790 open 89%
long __fastcall ooParentFromTypeSpec(IMetaDataImport2 *imd, unsigned token, unsigned long *flagsOut,
                                     unsigned *parent)
{
    const unsigned char *sig;
    unsigned long cb;
    unsigned long off;
    unsigned kind;

    ((IMDI2 *)imd)->vtbl->GetTypeSpecFromToken(imd, token, &sig, &cb);
    if (IMetaPeekElementType(sig, cb, &off) == ELEMENT_TYPE_GENERICINST) {
        unsigned long off1 = off + 1;
        IMetaPeekElementType(sig + off1, cb - off1, &off);
        CorSigUncompressToken(sig + off1 + off + 1, parent);
        if ((*parent & 0xff000000) == 0x1000000) {
            *flagsOut = 0;
        } else if (((IMDI2 *)imd)->vtbl->GetTypeDefProps(imd, *parent, 0, 0, 0, flagsOut, 0) < 0) {
            assert(g_1003abb0, 0x21b);
        }
        kind = *parent & 0xff000000;
        if (kind == 0x1000000 || kind == 0x2000000)
            return 0;
    }
    return 1;
}
