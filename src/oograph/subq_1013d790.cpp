// @ 0x1013d790 open 93% frame: sig/cb/off slots in another order (off at -4, sig -8, cb -0xc; original sig -4, cb -8, off -0xc); profile moved the generic-instance path to the cold area
// oograph.obj: the parent token of a generic-instance typespec.
// Returns 0 when the parent is a typedef/typeref (usable), 1 when the spec is
// not a generic instance or has no such parent, negative on COM failure.
struct IMetaDataImport2;

enum CorElementType { ELEMENT_TYPE_GENERICINST = 0x15 };

CorElementType IMetaPeekElementType(const unsigned char *sig, unsigned long length, unsigned long *offset);
unsigned long CorSigUncompressToken(const unsigned char *sig, unsigned int *token);

void __fastcall assert(void *context, unsigned line);
extern void *g_1003abb0;

struct IMetaDataImport2Vtbl {
    void *slot[12];
    long (__stdcall *GetTypeDefProps)(IMetaDataImport2 *, unsigned, void *, void *, void *, unsigned long *, void *);
    void *slot13[31];
    long (__stdcall *GetTypeSpecFromToken)(IMetaDataImport2 *, unsigned, const unsigned char **, unsigned long *);
};

struct IMetaDataImport2 {
    IMetaDataImport2Vtbl *vptr;
};

long __fastcall ooParentFromTypeSpec(IMetaDataImport2 *imd, unsigned token, unsigned long *flagsOut, unsigned *parent)
{
    unsigned long off = 0;
    unsigned long cb;
    const unsigned char *sig;

    imd->vptr->GetTypeSpecFromToken(imd, token, &sig, &cb);
    if (IMetaPeekElementType(sig, cb, &off) == ELEMENT_TYPE_GENERICINST) {
        unsigned long next = off + 1;
        IMetaPeekElementType(sig + next, cb - next, &off);
        CorSigUncompressToken(sig + next + off + 1, parent);
        if ((*parent & 0xff000000) == 0x1000000) {
            *flagsOut = 0;
        } else if (imd->vptr->GetTypeDefProps(imd, *parent, 0, 0, 0, flagsOut, 0) < 0) {
            assert(g_1003abb0, 0x21b);
        }
        unsigned kind = *parent & 0xff000000;
        if (kind == 0x1000000 || kind == 0x2000000)
            return 0;
    }
    return 1;
}
