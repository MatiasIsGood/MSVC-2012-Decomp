// Decompiled functions from imeta.obj.
#include "fleet/tuple_s035.h"
#include "pool.h"
#include <stdarg.h>

// ---- Signature compression -------------------------------------------------

struct tagCORSIG {
    unsigned size;
    unsigned char data[1];
};

unsigned long CorSigCompressData(unsigned long data, void *p);
unsigned long CorSigUncompressData(const unsigned char *p, unsigned long *out);
unsigned long CorSigCompressToken(unsigned int token, void *p);
unsigned long CorSigUncompressToken(const unsigned char *p, unsigned long *out);
unsigned long IMetaSkipSigModifier(const unsigned char **, const unsigned char *);
int IMetaFindPinnedInSigModifier(const unsigned char *, const unsigned char *);

// @ 0x101ee1b0 exact
unsigned long CorSigCompressToken(unsigned int token, void *pData)
{
    unsigned long type = token & 0xff000000;
    unsigned long rid = token & 0xffffff;
    if (rid > 0x3ffffff)
        return (unsigned long)-1;
    unsigned long compressed = rid << 2;
    if (type == 0x01000000)
        compressed |= 1;
    else if (type == 0x1b000000)
        compressed |= 2;
    else if (type == 0x72000000)
        compressed |= 3;
    return CorSigCompressData(compressed, pData);
}

// @ 0x101ee200 open other: the original keeps the sign bit in a callee-saved register across the call
unsigned long CorSigUncompressSignedInt(const unsigned char *pData, int *pInt)
{
    unsigned long value;
    unsigned long len = CorSigUncompressData(pData, &value);
    if (len == (unsigned long)-1)
        return len;
    if (value & 1) {
        if (len == 1) value |= 0xffffffc0;
        else if (len == 2) value |= 0xffffe000;
        else value |= 0xf0000000;
    }
    *pInt = (int)(value >> 1);
    return len;
}

// ---- Method headers --------------------------------------------------------

struct COR_ILMETHOD_SECT {
    unsigned char flags;
    unsigned DataSize() const;
    const COR_ILMETHOD_SECT *Next() const;
};

struct tagCOR_ILMETHOD_FAT {
    unsigned char first;
    unsigned char field_1;
    unsigned short field_2;
    unsigned field_4;
    const COR_ILMETHOD_SECT *GetSect() const;
    bool IsFat() const;
};

struct tagCOR_ILMETHOD_TINY {
    unsigned char first;
    bool IsTiny() const;
};

struct COR_ILMETHOD_SECT_EH {
    unsigned char flags;
    unsigned char c1;
    unsigned char c2;
    unsigned char c3;
    unsigned EHCount() const;
};

struct COR_ILMETHOD_DECODER {
    unsigned char field_0[0x18];
    COR_ILMETHOD_SECT_EH *eh;
    unsigned EHCount() const;
};

static unsigned divu(unsigned a, unsigned b) { return a / b; }

// @ 0x101ee2c0 exact
unsigned COR_ILMETHOD_DECODER::EHCount() const
{
    return eh ? eh->EHCount() : 0;
}

// @ 0x101ee2d0 exact
unsigned COR_ILMETHOD_SECT_EH::EHCount() const
{
    if (flags & 0x40)
        return divu((c3 << 8 | c2) << 8 | c1, 0x18);
    return divu(c1, 0xc);
}

// @ 0x101ee300 exact
const COR_ILMETHOD_SECT *tagCOR_ILMETHOD_FAT::GetSect() const
{
    if (!(first & 8)) return 0;
    unsigned p = (unsigned)this + field_4 + (field_1 >> 4) * 4 + 3;
    return (const COR_ILMETHOD_SECT *)(p & ~3);
}

// @ 0x101f1d50 exact
bool tagCOR_ILMETHOD_FAT::IsFat() const { return (first & 7) == 3; }

// @ 0x101f1d60 exact
bool tagCOR_ILMETHOD_TINY::IsTiny() const { return (first & 3) == 2; }

// @ 0x101f1df0 exact
const COR_ILMETHOD_SECT *COR_ILMETHOD_SECT::Next() const
{
    if (!(flags & 0x80)) return 0;
    return (const COR_ILMETHOD_SECT *)(((unsigned)this + DataSize() + 3) & ~3);
}

// ---- Signature builder -----------------------------------------------------

enum CorElementType { ELEMENT_TYPE_END = 0 };

struct tagCORSIGBUILDER {
    unsigned char *buffer;
    unsigned used;
    unsigned capacity;
};

// @ 0x101ee780 exact
void IMetaCheckSize(tagCORSIGBUILDER *b, unsigned long size)
{
    unsigned cap = b->capacity;
    if (cap - b->used < size) {
        do { cap += cap; } while (cap - b->used < size);
        b->capacity = cap;
    }
    unsigned char *p = (unsigned char *)getmem(8, b->capacity);
    memcpy(p, b->buffer, b->used);
    b->buffer = p;
}

// @ 0x101ef3b0 exact
void IMetaEncodeByte(tagCORSIGBUILDER *b, unsigned char byte)
{
    IMetaCheckSize(b, 1);
    b->buffer[b->used++] = byte;
}

// @ 0x101ef400 forced frame align pad
void IMetaEncodeElementType(tagCORSIGBUILDER *b, CorElementType et)
{
    IMetaCheckSize(b, 1);
    unsigned char *dest = b->buffer + b->used;
    __assume(dest != 0); // Keep the address sum in eax rather than an indexed store.
    *dest = (unsigned char)et;
    ++b->used;
}

// @ 0x101ef3d0 forced frame align pad
void IMetaEncodeCorsig(tagCORSIGBUILDER *b, tagCORSIG *sig)
{
    IMetaCheckSize(b, sig->size);
    memcpy(b->buffer + b->used, sig->data, sig->size);
    b->used += sig->size;
}

// @ 0x101ef420 forced frame align pad
void IMetaEncodeToken(tagCORSIGBUILDER *b, unsigned int token)
{
    IMetaCheckSize(b, 4);
    b->used += CorSigCompressToken(token, b->buffer + b->used);
}

// @ 0x101ef450 forced frame align pad
void IMetaEncodeULong(tagCORSIGBUILDER *b, unsigned long data)
{
    IMetaCheckSize(b, 4);
    b->used += CorSigCompressData(data, b->buffer + b->used);
}

// @ 0x101f0d60 exact
tagCORSIGBUILDER *IMetaGetNewCorsigBuilder(unsigned long a, int pool)
{
    tagCORSIGBUILDER *p = (tagCORSIGBUILDER *)getmem(8, sizeof(tagCORSIGBUILDER));
    p->used = 0;
    p->capacity = 16;
    p->buffer = (unsigned char *)getmem(8, 16);
    return p;
}

// @ 0x101eff10 exact
tagCORSIG *IMetaGetCorsigFromCorsigBuilder(tagCORSIGBUILDER *b, int pool)
{
    tagCORSIG *sig = (tagCORSIG *)getmem(pool, b->used + 4);
    memcpy(&sig->data, b->buffer, b->used);
    sig->size = b->used & 0xff;
    return sig;
}

// ---- Tokens ----------------------------------------------------------------

// @ 0x101f16c0 open regalloc: the original keeps the signature pointer in ebx, the build uses esi/edi
int IMetaIsByRefOrPinned(tagCORSIG *sig)
{
    const unsigned char *p = sig->data;
    const unsigned char *end = sig->data + sig->size;
    IMetaSkipSigModifier(&p, end);
    if ((*p & 0x10) != 0) return 1;
    return IMetaFindPinnedInSigModifier(p, end) != 0;
}

// @ 0x101f17b0 exact
int IMetaIsTypeToken(unsigned int token)
{
    unsigned long t = token & 0xff000000;
    return t == 0x01000000 || t == 0x02000000 || t == 0x1b000000;
}

// @ 0x101f17e0 exact
unsigned long IMetaMakeClassSigTok(unsigned char *p, int, int token)
{
    unsigned long r = CorSigCompressToken(token, p);
    if ((int)r < 0) {
        *(unsigned long *)p = token & 0xffffff;
        r = 4;
    }
    return r;
}

// @ 0x101f1810 exact
void IMetaMakeValueTypeOrClassSig(tagCORSIG *sig, int, unsigned char, int token)
{
    sig->data[0] = 0x12;
    unsigned long r = CorSigCompressToken(token, &sig->data[1]);
    if ((int)r < 0) {
        *(unsigned long *)&sig->data[1] = token & 0xffffff;
        sig->size = 5;
    } else {
        sig->size = (unsigned char)r + 1;
    }
}

struct _GUID {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};
extern "C" unsigned char g_10020be0[16];
extern "C" unsigned char g_10020bf0[16];

// @ 0x101f1850 exact
unsigned char IMetaMapGuidToChksum(_GUID *p)
{
    if (memcmp(p, &g_10020bf0, 16) == 0) return 1;
    unsigned int x = memcmp(p, &g_10020be0, 16) != 0;
    x = (x - 1) & 2;
    return (unsigned char)x;
}

// ---- Scope -----------------------------------------------------------------

struct IMDInternalImport {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual int __stdcall GetMethodProps(unsigned, unsigned *, unsigned short *, unsigned long,
        unsigned long *, unsigned long *, const unsigned char **, unsigned long *,
        unsigned long *, unsigned long *) = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void __stdcall GetSigFromToken(unsigned long, const unsigned char **, unsigned long *) = 0;
    // Simplified stand-ins for the other virtual calls used by this file.
    virtual int __stdcall GetMemberFlagsStub(unsigned long, unsigned long *) = 0;
    virtual int __stdcall GetMethodPropsStub(unsigned long, unsigned long *) = 0;
    virtual int __stdcall GetModuleRefNameStub(unsigned long, unsigned short *, unsigned long, unsigned long *) = 0;
    virtual int __stdcall FindTypeRefStub(unsigned int *, const unsigned short *, unsigned short, unsigned long) = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual int __stdcall GetMemberProps(unsigned, unsigned *, unsigned short *, unsigned long,
        unsigned long *, unsigned long *, const unsigned char **, unsigned long *,
        unsigned long *, unsigned long *, unsigned long *, const void **, unsigned long *) = 0;
};

struct tagCILMETASCOPE {
    unsigned char field_0[0x18];
    IMDInternalImport *p18;
    void *p1c;
};

unsigned long IMetaGetFieldRVA(tagCILMETASCOPE *, unsigned long);

// @ 0x101f0d90 exact
unsigned long IMetaGetRVA(tagCILMETASCOPE *scope, unsigned long token)
{
    return (token & 0xff000000) == 0x04000000 ? IMetaGetFieldRVA(scope, token) : 0;
}

// @ 0x101f0db0 exact
void IMetaGetSigFromToken(tagCILMETASCOPE *scope, unsigned long token, const unsigned char **ppSig, unsigned long *pcSig)
{
    scope->p18->GetSigFromToken(token, ppSig, pcSig);
}

// ---- Metadata import calls -------------------------------------------------

extern "C" int g_1003a830;
void assert(const char *, unsigned long);

unsigned long CorSigUncompressToken(const unsigned char *, unsigned long *);
unsigned long scopeTokenStub(tagCILMETASCOPE *, tagCILMETASCOPE *, unsigned long);
unsigned long CopySigModifierStub(tagCILMETASCOPE *, tagCILMETASCOPE *, const unsigned char *, const unsigned char *, unsigned long, unsigned long *);
unsigned long CopySubSignatureStub(tagCILMETASCOPE *, tagCILMETASCOPE *, const unsigned char *, const unsigned char *, unsigned long, unsigned long *);
void CopySigStub(tagCILMETASCOPE *, tagCILMETASCOPE *, const unsigned char *, const unsigned char **, unsigned long);
void EmitStub(tagCILMETASCOPE *, void *);
unsigned long DefineMemberDefStub(tagCILMETASCOPE *, char *, unsigned char *, unsigned long, unsigned long);
void *IMetaGetMSCorLibScopeStub(tagCILMETASCOPE *);

// @ 0x101f0890 exact
unsigned long IMetaGetMemberFlags(tagCILMETASCOPE *scope, unsigned int token)
{
    unsigned long flags = 0;
    scope->p18->GetMemberProps(token, 0, 0, 0, 0, &flags, 0, 0, 0, 0, 0, 0, 0);
    return flags;
}

// @ 0x101f1530 exact
int IMetaHasSecurityCheck(tagCILMETASCOPE *scope, unsigned int token)
{
    unsigned long flags;
    scope->p18->GetMethodProps(token, 0, 0, 0, 0, &flags, 0, 0, 0, 0);
    return flags & 0x4000;
}

// @ 0x101f09e0 open other: the assert message string contents are not reproduced
unsigned int IMetaGetMethodParentToken(tagCILMETASCOPE *scope, unsigned int token)
{
    unsigned long parent = 0;
    int r = scope->p18->GetMethodPropsStub(token, &parent);
    if (r < 0) {
        assert("bad token", 0x122d);
        return (unsigned int)-1;
    }
    return parent;
}

// @ 0x101f0b10 open other: the module-name call takes a second buffer length argument
unsigned short *IMetaGetModuleRefName(tagCILMETASCOPE *scope, unsigned int token, int)
{
    unsigned short name[1] = {0};
    unsigned long needed;
    scope->p18->GetModuleRefNameStub(token, name, 1, &needed);
    unsigned short *result = (unsigned short *)getmem(32, needed * 2);
    scope->p18->GetModuleRefNameStub(token, result, needed, &needed);
    return result;
}

// @ 0x101f1460 open other: assert messages and the MSCOREE scope lookup are not reproduced
unsigned int IMetaGetTypeRefToken(tagCILMETASCOPE *scope, unsigned int *token, const unsigned short *name, int len)
{
    if (*token == 0) {
        unsigned long scopeToken = 0;
        tagCILMETASCOPE *mscorlib = (tagCILMETASCOPE *)IMetaGetMSCorLibScopeStub(scope);
        int r = mscorlib->p18->FindTypeRefStub(token, name, len, scopeToken);
        if (r < 0) {
            r = scope->p18->FindTypeRefStub(token, name, len, scopeToken);
            if (r < 0) assert("bad type ref", 0x1219);
        }
    }
    return *token;
}

// @ 0x101eec50 open other: assert message contents are not reproduced
unsigned long IMetaCopySigToken(tagCILMETASCOPE *a, tagCILMETASCOPE *b, const unsigned char *p, const unsigned char *end, unsigned long limit, unsigned long *out)
{
    unsigned long token;
    unsigned long len = CorSigUncompressToken(p, &token);
    if (len > limit) {
        assert("out of range", 0xa9d);
        return 0;
    }
    unsigned long newToken = scopeTokenStub(a, b, token);
    *out += CorSigCompressToken((unsigned int)newToken, (void *)end);
    return len;
}

// @ 0x101ef050 open other: signature modifier copying details differ
unsigned long IMetaCopyTypeSig(tagCILMETASCOPE *a, tagCILMETASCOPE *b, const unsigned char *p, const unsigned char *end, unsigned long limit, unsigned long *out)
{
    unsigned long n = CopySigModifierStub(a, b, p, end, limit, out);
    return n + CopySubSignatureStub(a, b, p + n, end, limit - n, out);
}

// @ 0x101ef360 open other: CStream construction and the emitter interface are not reproduced
void IMetaEmit(tagCILMETASCOPE *scope, unsigned long (__fastcall *fn)(unsigned char *, unsigned long))
{
    void *stream = operator new(0x10);
    if (stream) {
        *(void **)stream = (void *)0;
        *(unsigned *)((char *)stream + 8) = 1;
    }
    *(void **)((char *)stream + 4) = (void *)fn;
    EmitStub(scope, stream);
}

// @ 0x101ee810 open regalloc: the original saves ecx twice in the prologue
tagCORSIG *IMetaCopyCorSigToScope(tagCILMETASCOPE *a, tagCILMETASCOPE *b, tagCORSIG *sig, int pool)
{
    const unsigned char *p;
    CopySigStub(a, b, sig->data, &p, sig->size);
    tagCORSIG *result = (tagCORSIG *)getmem(pool, sig->size + 4);
    result->size = sig->size;
    memcpy(&result->data, p, sig->size);
    return result;
}

// @ 0x101ee400 open other: the member-definition call passes two corsigs
unsigned long IMetaAddNewMemberDef(tagCILMETASCOPE *scope, char *name, unsigned long, unsigned char, tagCORSIG *sig1, tagCORSIG *sig2, unsigned long flags, unsigned char, unsigned int)
{
    tagCORSIGBUILDER *b = IMetaGetNewCorsigBuilder(0, 0);
    IMetaEncodeByte(b, 0);
    IMetaEncodeULong(b, flags);
    IMetaEncodeCorsig(b, sig1);
    IMetaEncodeCorsig(b, sig2);
    return DefineMemberDefStub(scope, name, b->buffer, b->used, 0);
}

// ---- Delay-load functors ---------------------------------------------------

struct HINSTANCE__;
extern "C" __declspec(dllimport) void *__stdcall GetProcAddress(void *, const char *);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern int GetMSCOREE(void **);
extern "C" char g_1003a80c[];
extern "C" char g_1003a7dc[];
extern "C" char g_1003a7f4[];

namespace LegacyActivationShim { namespace Util {

template <class T> const char *delayFuncName();
template <> const char *delayFuncName<int __stdcall(unsigned char *, unsigned long, unsigned char **, unsigned long *)>() { return g_1003a80c; }
template <> const char *delayFuncName<long __stdcall(const unsigned short *, const unsigned short *, const unsigned short *, unsigned long, unsigned long, unsigned short *, unsigned long, unsigned long *, unsigned short *, unsigned long, unsigned long *)>() { return g_1003a7dc; }
template <> const char *delayFuncName<void __stdcall(unsigned char *)>() { return g_1003a7f4; }

template <class T> struct DelayLoadFunctor {
    void *field_0;
    void *field_4;
    void *field_8;
    long Init(HINSTANCE__ *h, const char *name);
};
template <class T>
long DelayLoadFunctor<T>::Init(HINSTANCE__ *h, const char *)
{
    void *proc = GetProcAddress(h, delayFuncName<T>());
    if (!proc) {
        unsigned long e = GetLastError();
        // HRESULT_FROM_WIN32
        return (long)e <= 0 ? (long)e : (long)((e & 0xffff) | 0x80070000);
    }
    field_8 = proc;
    return 0;
}
// @ 0x101f1c30 exact
template struct DelayLoadFunctor<int __stdcall(unsigned char *, unsigned long, unsigned char **, unsigned long *)>;
// @ 0x101f1c70 exact
template struct DelayLoadFunctor<long __stdcall(const unsigned short *, const unsigned short *, const unsigned short *, unsigned long, unsigned long, unsigned short *, unsigned long, unsigned long *, unsigned short *, unsigned long, unsigned long *)>;
// @ 0x101f1cb0 exact
template struct DelayLoadFunctor<void __stdcall(unsigned char *)>;

}}

// ---- EH sorting ------------------------------------------------------------

struct EHClause {
    int field_0;
    int tryOffset;
    int flags;
    int classToken;
    int handlerOffset;
    int data;
};

// @ 0x101f1d70 exact
int __cdecl MSILEHClauseSort(const void *pa, const void *pb)
{
    const EHClause *a = (const EHClause *)pa;
    const EHClause *b = (const EHClause *)pb;
    if (a->tryOffset != b->tryOffset) return a->tryOffset - b->tryOffset;
    if (a->flags != b->flags) return a->flags - b->flags;
    return a->classToken - b->classToken;
}

struct EHMarker {
    int field_0;
    int field_4;
    int kind;
};

// @ 0x101f1da0 exact
int __cdecl MSILEHMarkerSort(const void *pa, const void *pb)
{
    const EHMarker *a = (const EHMarker *)pa;
    const EHMarker *b = (const EHMarker *)pb;
    if (a->field_0 != b->field_0) return a->field_0 - b->field_0;
    int result;
    if (a->kind == 7 || b->kind == 0)
        result = -1;
    else
        result = (b->kind == 7 || a->kind == 0) ? 1 : (b->kind != 5) * 2 - 1;
    return result;
}

// ---- Forward declarations used by the stubs above --------------------------

unsigned long CorSigUncompressToken(const unsigned char *, unsigned long *) { return 0; }
unsigned long scopeTokenStub(tagCILMETASCOPE *, tagCILMETASCOPE *, unsigned long) { return 0; }
unsigned long CopySigModifierStub(tagCILMETASCOPE *, tagCILMETASCOPE *, const unsigned char *, const unsigned char *, unsigned long, unsigned long *) { return 0; }
unsigned long CopySubSignatureStub(tagCILMETASCOPE *, tagCILMETASCOPE *, const unsigned char *, const unsigned char *, unsigned long, unsigned long *) { return 0; }
void CopySigStub(tagCILMETASCOPE *, tagCILMETASCOPE *, const unsigned char *, const unsigned char **, unsigned long) {}
void EmitStub(tagCILMETASCOPE *, void *) {}
unsigned long DefineMemberDefStub(tagCILMETASCOPE *, char *, unsigned char *, unsigned long, unsigned long) { return 0; }
void *IMetaGetMSCorLibScopeStub(tagCILMETASCOPE *) { return 0; }
