// build: /Zc:wchar_t- /GS
// IMetaGetStrongAssemblyName from imeta.obj.

struct tagCILMETASCOPE;

struct ASSEMBLYMETADATA {
    unsigned short usMajorVersion;
    unsigned short usMinorVersion;
    unsigned short usBuildNumber;
    unsigned short usRevisionNumber;
    unsigned short *szLocale;
    unsigned long cbLocale;
    unsigned long *rProcessor;
    unsigned long ulProcessor;
    void *rOS;
    unsigned long ulOS;
};

struct IMetaDataAssemblyImport {
    virtual long __stdcall slot0() = 0;
    virtual long __stdcall slot1() = 0;
    virtual long __stdcall slot2() = 0;
    virtual long __stdcall GetAssemblyProps(unsigned token, const void **ppbPublicKeyOrToken,
        unsigned long *pcbPublicKeyOrToken, unsigned short *szName, unsigned long cchName,
        unsigned long *pchName, ASSEMBLYMETADATA *pMetaData, unsigned long *pdwAssemblyFlags) = 0;
    virtual long __stdcall GetAssemblyRefProps(unsigned token, const void **ppbPublicKeyOrToken,
        unsigned long *pcbPublicKeyOrToken, unsigned short *szName, unsigned long cchName,
        unsigned long *pchName, ASSEMBLYMETADATA *pMetaData, const void **ppbHashValue,
        unsigned long *pcbHashValue, unsigned long *pdwAssemblyRefFlags) = 0;
};

struct tagCILMETASCOPE {
    char field_0[0x18];
    void *field_18;
    void *field_1c;
    IMetaDataAssemblyImport *asmimport; // 0x20
};

extern unsigned short *g_103f9994; // locale buffer
extern unsigned g_103f9998;        // locale buffer capacity
extern unsigned short g_1001a880[]; // L"neutral"
extern unsigned short g_1001a890[]; // format with the public key token
extern unsigned short g_1001a900[]; // format without it
extern unsigned short g_1003a8c8[]; // L", Retargetable=Yes"

char *getmem(unsigned pool, unsigned size);
int sub_1013d6d0(const unsigned char *src, unsigned cb, unsigned short *dst);

namespace LegacyActivationShim {
int StrongNameTokenFromPublicKey(unsigned char *publicKeyBlob, unsigned long cbPublicKeyBlob,
                                 unsigned char **strongNameToken, unsigned long *cbStrongNameToken);
void StrongNameFreeBuffer(unsigned char *strongNameToken);
}

extern "C" {
__declspec(dllimport) int __cdecl _snwprintf_s(unsigned short *, unsigned, unsigned, const unsigned short *, ...);
__declspec(dllimport) int __cdecl wcsncpy_s(unsigned short *, unsigned, const unsigned short *, unsigned);
__declspec(dllimport) int __cdecl wcscat_s(unsigned short *, unsigned, const unsigned short *);
unsigned int __cdecl wcslen(const unsigned short *);
}

// @ 0x1013d410 open 87% regalloc: the original keeps token in esi, scope in ebx and len in edi (esi reused for 0x1000), and has no /GS GSCopy slot for scope; mine spills scope to a GSCopy slot, which shifts every stack slot by 8. Block order is profile-driven (hot/cold split, 137 cold bytes).
unsigned short *IMetaGetStrongAssemblyName(tagCILMETASCOPE *scope, unsigned token, int flag)
{
    unsigned short buf[0x1000];
    unsigned long cch = 0;
    unsigned long cbKey = 0;
    unsigned long flags = 0;

    if (g_103f9994 == 0) {
        g_103f9994 = (unsigned short *)getmem(0x20, 0x3c);
        g_103f9998 = 0x1e;
    }
    ASSEMBLYMETADATA md = {};
    const void *key;
    unsigned char *tokenBuf;
    unsigned long cbToken;
    unsigned short *culture;
    unsigned len;
    int n;
    unsigned short *out;

    if ((token & 0xff000000) == 0x20000000) {
        scope->asmimport->GetAssemblyProps(token, 0, &cbKey, buf, 0x1000, &cch, &md, &flags);
        cch--;
        if (md.cbLocale != 0) {
            if (g_103f9998 < md.cbLocale)
                g_103f9994 = (unsigned short *)getmem(0x20, md.cbLocale * 2);
            md.szLocale = g_103f9994;
        } else {
            md.szLocale = 0;
        }
        scope->asmimport->GetAssemblyProps(token, &key, &cbKey, 0, 0, 0, &md, 0);
    } else {
        scope->asmimport->GetAssemblyRefProps(token, 0, &cbKey, buf, 0x1000, &cch, &md, 0, 0, &flags);
        cch--;
        if (md.cbLocale != 0) {
            if (g_103f9998 < md.cbLocale)
                g_103f9994 = (unsigned short *)getmem(0x20, md.cbLocale * 2);
            md.szLocale = g_103f9994;
        } else {
            md.szLocale = 0;
        }
        scope->asmimport->GetAssemblyRefProps(token, &key, &cbKey, 0, 0, 0, &md, 0, 0, 0);
    }
    if (md.szLocale != 0 && g_103f9998 < md.cbLocale) {
        g_103f9994 = (unsigned short *)getmem(0x20, md.cbLocale * 2);
        md.szLocale = g_103f9994;
    }
    culture = md.szLocale;
    if (culture == 0 || *culture == 0)
        culture = g_1001a880;
    n = _snwprintf_s(buf + cch, 0x1000 - cch, (unsigned)-1,
                     cbKey != 0 ? g_1001a890 : g_1001a900,
                     md.usMajorVersion, md.usMinorVersion, md.usBuildNumber, md.usRevisionNumber, culture);
    len = cch + n;
    if (cbKey != 0) {
        if ((flags & 1) == 0) {
            len += sub_1013d6d0((const unsigned char *)key, cbKey, buf + len);
        } else {
            tokenBuf = 0;
            cbToken = 0;
            LegacyActivationShim::StrongNameTokenFromPublicKey((unsigned char *)key, cbKey, &tokenBuf, &cbToken);
            len += sub_1013d6d0(tokenBuf, cbToken, buf + len);
            LegacyActivationShim::StrongNameFreeBuffer(tokenBuf);
        }
    }
    if (flags & 0x100) {
        wcscat_s(buf + len, 0x1000 - len, g_1003a8c8);
        len += 0x12; // wcslen(L", Retargetable=Yes")
    }
    len++;
    out = (unsigned short *)getmem(0x20, len * 2);
    wcsncpy_s(out, len, buf, (unsigned)-1);
    return out;
}
