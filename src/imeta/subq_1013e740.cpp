// The signature of the type a metadata token names, as a CORSIG (imeta.obj).
#include "metadata.h"

struct tagOOHASH;
struct tagOONODE {
    char field_0[0x30];
    unsigned char kind;         // +0x30
    char field_31[3];
    unsigned char flags;        // +0x34
};
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;      // +0x2f4
    tagOOHASH *types;           // +0x328
};

int ooTypeHasShortcut(tagOOHASH *hash, unsigned token, CorElementType *type);
tagOONODE *ooFindType(tagOOHASH *hash, unsigned token);
unsigned long CorSigCompressToken(unsigned token, void *out);
void IMetaGetMethodSigFromToken(tagCILMETASCOPE *scope, unsigned long token,
                                const unsigned char **signature, unsigned long *size);

// @ 0x1013e740 open 81% regalloc: rebuilt from the 2005 IMetaGetTypeSigFromToken; the 2012 dispatch (TypeSpec tested first, then TypeRef/TypeDef, FieldDef/MethodDef/MemberRef in the cold chain), the import calls (0xb0 4 args, 0x7c 8 args, 0xe4 12 args) and the signature tail are reconstructed, but the profiled build's block order, register allocation (metadata scope kept in ecx, mod spilled at [ebp-0xc]) and stack slots differ
tagCORSIG *__fastcall IMetaGetTypeSigFromToken(tagMOD *mod, unsigned token, int withPrefix,
                                               CorElementType prefix)
{
    unsigned type = token & 0xff000000;
    unsigned long len = 0;
    const unsigned char *sig = 0;
    unsigned long cb = 0;
    unsigned long tmpWords[2];
    unsigned char *tmp = (unsigned char *)tmpWords;
    tagCORSIG *r;

    switch (type) {
    case 0x1b000000:                                            // TypeSpec
        mod->scope.import->GetTypeSpecFromToken(token, &sig, &cb);
        break;
    case 0x01000000:                                            // TypeRef
    case 0x02000000: {                                          // TypeDef
        CorElementType shortType;
        if (ooTypeHasShortcut(mod->types, token, &shortType) != 0) {
            r = (tagCORSIG *)getmem(0, (withPrefix != 0) + 5);
            if (withPrefix != 0)
                r->data[0] = (unsigned char)prefix;
            r->data[withPrefix != 0] = (unsigned char)shortType;
            r->size = (withPrefix != 0) + 1;
            return r;
        }
        unsigned long n = CorSigCompressToken(token, tmp);
        len = (withPrefix != 0) + 1 + n;
        r = (tagCORSIG *)getmem(0, len + 4);
        if (withPrefix != 0)
            r->data[0] = (unsigned char)prefix;
        r->data[withPrefix != 0] = (unsigned char)(0x12 - ((ooFindType(mod->types, token)->flags & 2) != 0));
        memcpy(&r->data[(withPrefix != 0) + 1], tmp, n);
        r->size = len;
        return r;
    }
    case 0x04000000:                                            // FieldDef
        mod->scope.import->GetFieldProps(token, 0, 0, 0, 0, 0, &sig, &cb, 0, 0, 0);
        sig++;
        cb--;
        break;
    case 0x0a000000:                                            // MemberRef
        mod->scope.import->GetMemberRefProps(token, 0, 0, 0, 0, &sig, &cb);
        if (*sig == 6)
            IMetaGetMethodSigFromToken(&mod->scope, token, &sig, &cb);
        break;
    case 0x06000000:                                            // MethodDef
        IMetaGetMethodSigFromToken(&mod->scope, token, &sig, &cb);
        len = cb;
        break;
    default:
        return 0;
    }
    len = cb + (withPrefix != 0);
    r = (tagCORSIG *)getmem(0, len + 4);
    if (withPrefix != 0)
        r->data[0] = (unsigned char)prefix;
    memcpy(&r->data[withPrefix != 0], sig, cb);
    r->size = len;
    return r;
}
