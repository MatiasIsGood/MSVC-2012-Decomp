// build: /GS /Zc:wchar_t-
// Defining and deleting members in a metadata scope (imeta.obj).
#include "metadata.h"

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned page, unsigned long flags, const char *text,
                                                                   int length, unsigned short *out, int max);

// @ 0x101ef260 exact
unsigned long IMetaDefineMemberRef(tagCILMETASCOPE *scope, char *name, unsigned char *sig, unsigned long sigSize,
                                   unsigned parent)
{
    unsigned short wide[0x101e];
    unsigned ref;
    VERIFY_AT(0x125d, MultiByteToWideChar(65001, 0, name, -1, wide, 0x101e) >= 0);
    VERIFY_AT(0x1261, scope->emit->DefineMemberRef(parent, wide, sig, sigSize, &ref) >= 0);
    return ref;
}

// @ 0x101ef1c0 exact
unsigned long IMetaDefineMemberDef(tagCILMETASCOPE *scope, char *name, unsigned long, const unsigned char *sig,
                                   unsigned long sigSize, unsigned parent)
{
    unsigned short wide[0x101e];
    unsigned method;
    VERIFY_AT(0x1243, MultiByteToWideChar(65001, 0, name, -1, wide, 0x101e) >= 0);
    VERIFY_AT(0x1248, scope->emit->DefineMethod(parent, wide, 0x13, sig, sigSize, 0, 0, &method) >= 0);
    return method;
}

// @ 0x101ef2f0 exact
void IMetaDeleteMethodDef(tagCILMETASCOPE *scope, int method, int)
{
    VERIFY_AT(0x30f, scope->emit->DeleteToken(method) >= 0);
    HCORENUM refs = 0;
    unsigned ref;
    unsigned long count;
    do {
        if (scope->import->EnumMemberRefs(&refs, method, &ref, 1, &count) != 0 || !count)
            return;
    } while (scope->emit->SetParent(ref, 0) >= 0);
    assert(IMETA_FILE, 0x31b);
    __assume(0);
}
