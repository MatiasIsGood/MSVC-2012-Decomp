// @ 0x1013e740 open 84% other: rebuilt from the 2005 source (imeta.c) and the 17.00 listing; the TypeSpec withPrefix tail, the vtable access shape and the profile block placement still differ
// IMetaGetTypeSigFromToken: the type signature that names a token as a CORSIG,
// optionally prefixed by a CorElementType byte. The 2005 source (imeta.c) gives the logic.
struct tagCORSIG {
    unsigned long size;
    unsigned char data[1];
};
enum CorElementType {
    ELEMENT_TYPE_CLASS = 0x12,
};
struct OOHASH;
struct TypeEntry {
    char field_0[0x34];
    unsigned char field_34;
};
struct IMDInternalImport {
#define VS(n) virtual void __stdcall vf##n() = 0;
    VS(0) VS(1) VS(2) VS(3) VS(4) VS(5) VS(6) VS(7) VS(8) VS(9) VS(10)
    VS(11) VS(12) VS(13) VS(14) VS(15) VS(16) VS(17) VS(18) VS(19) VS(20)
    VS(21) VS(22) VS(23) VS(24) VS(25) VS(26) VS(27) VS(28) VS(29) VS(30)
    virtual long __stdcall GetMemberRefProps(unsigned, unsigned *, unsigned short *, unsigned long,
                                             unsigned long *, const unsigned char **, unsigned long *) = 0;
    VS(32) VS(33) VS(34) VS(35) VS(36) VS(37) VS(38) VS(39) VS(40) VS(41) VS(42) VS(43)
    virtual void __stdcall GetTypeSpecFromToken(unsigned long, const unsigned char **, unsigned long *) = 0;
    VS(45) VS(46) VS(47) VS(48) VS(49) VS(50) VS(51) VS(52) VS(53) VS(54) VS(55) VS(56)
    virtual int __stdcall md_0xe4(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long,
                                  unsigned long, unsigned long, unsigned long, unsigned long, unsigned long,
                                  unsigned long) = 0;
#undef VS
};
struct ScopeHolder {
    char field_0[0x18];
    IMDInternalImport *import;
};
struct tagMOD {
    char field_0[0x2f4];
    ScopeHolder holder;
    char field_310[0x18];
    OOHASH *ooHash;
};
char *getmem(unsigned, unsigned);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned int);
int ooTypeHasShortcut(OOHASH *, unsigned, unsigned *);
TypeEntry *__fastcall ooFindType(OOHASH *, unsigned);
unsigned long CorSigCompressToken(unsigned int token, void *p);
void IMetaGetMethodSigFromToken(unsigned long, unsigned long, const unsigned char **, unsigned long *);

tagCORSIG *__fastcall IMetaGetTypeSigFromToken(tagMOD *mod, unsigned token, int withPrefix,
                                               enum CorElementType prefix)
{
    unsigned type = token & 0xff000000;
    unsigned long len = 0;
    const unsigned char *sig = 0;
    unsigned long cb = 0;
    unsigned long tmpWords[2];
    unsigned char *tmp = (unsigned char *)tmpWords;
    tagCORSIG *r;
    ScopeHolder *scope = &mod->holder;
    IMDInternalImport *imp = scope->import;

    switch (type) {
    case 0x1b000000: {
        imp->GetTypeSpecFromToken(token, &sig, &len);
        cb = len;
        r = (tagCORSIG *)getmem(0, len + 4);
        memcpy(&r->data[0], sig, len);
        r->size = len;
        return r;
    }
    case 0x01000000:
    case 0x02000000: {
        unsigned long n;
        if (ooTypeHasShortcut(mod->ooHash, token, (unsigned *)tmp) != 0) {
            r = (tagCORSIG *)getmem(0, (withPrefix != 0) + 5);
            if (withPrefix != 0)
                r->data[0] = (unsigned char)prefix;
            r->data[withPrefix != 0] = tmp[0];
            r->size = (withPrefix != 0) + 1;
            return r;
        }
        n = CorSigCompressToken(token, tmp);
        len = (withPrefix != 0) + 1 + n;
        r = (tagCORSIG *)getmem(0, len + 4);
        if (withPrefix != 0)
            r->data[0] = (unsigned char)prefix;
        TypeEntry *entry = ooFindType(mod->ooHash, token);
        r->data[withPrefix != 0] = (unsigned char)(0x12 - ((entry->field_34 & 2) != 0));
        memcpy(&r->data[(withPrefix != 0) + 1], tmp, n);
        r->size = len;
        return r;
    }
    case 0x06000000:
        imp->md_0xe4(token, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        sig++;
        len = 0xffffffff;
        break;
    case 0x04000000:
        IMetaGetMethodSigFromToken(token, 0, &sig, &cb);
        len = 0xffffffff;
        break;
    case 0x0a000000:
        imp->GetMemberRefProps(token, 0, 0, 0, 0, &sig, &cb);
        if (*sig == 0x06) {
            sig++;
            len = 0xffffffff;
        }
        break;
    default:
        return 0;
    }
    if (len == 0xffffffff)
        len = cb - 1;
    if (withPrefix != 0)
        len++;
    r = (tagCORSIG *)getmem(0, len + 4);
    if (withPrefix != 0)
        r->data[0] = (unsigned char)prefix;
    memcpy(&r->data[withPrefix != 0], sig, len - (withPrefix != 0));
    r->size = len;
    return r;
}
