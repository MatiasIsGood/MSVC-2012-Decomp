// @ 0x1013dbe0 open 62%
// Strong-name token of a public key, through the CLR activation shim (imeta.obj).
// build: /GS

struct HINSTANCE__;
struct ICLRStrongName;
struct ClrUnknown {
    virtual void __stdcall slot0() = 0;
    virtual void __stdcall slot1() = 0;
    virtual void __stdcall Release() = 0;
};
struct ICLRStrongName : ClrUnknown {
    virtual void __stdcall slot3() = 0;
    virtual void __stdcall slot4() = 0;
    virtual void __stdcall slot5() = 0;
    virtual void __stdcall slot6() = 0;
    virtual void __stdcall slot7() = 0;
    virtual void __stdcall slot8() = 0;
    virtual void __stdcall slot9() = 0;
    virtual void __stdcall slot10() = 0;
    virtual void __stdcall slot11() = 0;
    virtual void __stdcall slot12() = 0;
    virtual void __stdcall slot13() = 0;
    virtual void __stdcall slot14() = 0;
    virtual void __stdcall slot15() = 0;
    virtual void __stdcall slot16() = 0;
    virtual void __stdcall slot17() = 0;
    virtual void __stdcall slot18() = 0;
    virtual void __stdcall slot19() = 0;
    virtual void __stdcall slot20() = 0;
    virtual void __stdcall slot21() = 0;
    virtual void __stdcall slot22() = 0;
    virtual void __stdcall slot23() = 0;
    virtual void __stdcall slot24() = 0;
    virtual void __stdcall slot25() = 0;
    virtual void __stdcall slot26() = 0;
    virtual long __stdcall StrongNameTokenFromPublicKey(unsigned char *, unsigned long,
                                                       unsigned char **, unsigned long *) = 0;
};

namespace LegacyActivationShim { namespace Util {
bool HasNewActivationAPIs();
long GetCLRStrongName(ICLRStrongName **);
typedef int __stdcall StrongNameTokenFn(unsigned char *, unsigned long, unsigned char **, unsigned long *);
template <class T> struct MscoreeFunctor {
    void *field_0;
    void *field_4;
    T *field_8;
    long Init(const char *name);
};
void __fastcall Release(MscoreeFunctor<StrongNameTokenFn> *);
} }

namespace LegacyActivationShim {

int __fastcall StrongNameTokenFromPublicKey(unsigned char *key, unsigned long keyLen,
                                            unsigned char **token, unsigned long *tokenLen)
{
    if (Util::HasNewActivationAPIs()) {
        ICLRStrongName *sn = 0;
        long hr = Util::GetCLRStrongName(&sn);
        if (hr < 0)
            return 0;
        return sn->StrongNameTokenFromPublicKey(key, keyLen, token, tokenLen) >= 0;
    }
    Util::MscoreeFunctor<Util::StrongNameTokenFn> functor;
    long hr = functor.Init(0);
    if (hr < 0)
        return 0;
    int result = functor.field_8(key, keyLen, token, tokenLen);
    Util::Release(&functor);
    if (hr < 0)
        return 0;
    return result;
}

}
