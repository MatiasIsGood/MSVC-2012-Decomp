// build: /Zc:wchar_t-
#include "imeta_internal.h"

__declspec(noreturn) void assert(const unsigned short *, int);
unsigned long CorSigUncompressData(const unsigned char *, unsigned long *);
unsigned IMetaResolveTypeRef(tagCILMETASCOPE *, unsigned, tagCILMETASCOPE *);

// @ 0x100ee010 forced 0,1,2,4,6,8,9,3,7/5
int IMetaIsMethodToken(tagCILMETASCOPE *scope, unsigned long token)
{
    unsigned kind = token & 0xff000000;
    if (kind != 0x06000000 && kind != 0x2b000000) {
        if (kind != 0x0a000000)
            return 0;
        const unsigned char *signature;
        if (scope->p18->GetMemberRefProps(token, 0, 0, 0, 0, &signature, 0) < 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x13d0);
        unsigned long flags;
        CorSigUncompressData(signature, &flags);
        int convention = flags & 0xf;
        if (convention >= 6) {
            __assume(convention >= 6);
            if (convention <= 8)
                return 0;
        }
    }
    return 1;
}

// @ 0x101b1a40 forced 0,2,4,6,8,9,10,1,7,3/5
int IMetaIsSafeLayout(tagCILMETASCOPE *scope, unsigned long type)
{
    if ((type & 0xff000000) == 0x01000000)
        type = IMetaResolveTypeRef(scope, type, scope);
    if ((type & 0xff000000) != 0x02000000)
        return 0;
    unsigned long flags;
    if (scope->p18->GetTypeDefProps(type, 0, 0, 0, &flags, 0) < 0)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x136b);
    unsigned layout = flags & 0x18;
    return layout == 0 || layout == 8;
}
