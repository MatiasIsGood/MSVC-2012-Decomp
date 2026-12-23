// build: ltcg /Zc:wchar_t-
// imeta.obj: IMetaGetCallSiteInfo - the argument kinds, sizes and signatures of a call
// site (method def, member ref, method spec); every output may be null.
#include "metadata.h"

int IMetaIsMethodToken(tagCILMETASCOPE *, unsigned long);
unsigned sub_1013d0b0(tagCILMETASCOPE *, unsigned);
unsigned long CorSigCompressToken(unsigned token, void *out);
unsigned long IMetaGetSigInfo(tagCILMETASCOPE *, const unsigned char *sig, unsigned long size,
                              unsigned *type, unsigned *bytes, tagCORSIG **typeSig, unsigned *parameters,
                              int *convention, int *hasThis, int pool, int *extra);

// @ 0x100ede90 open 86% regalloc: the call-site outputs are mapped from the listing, but argument order around IMetaGetSigInfo/getmem and the cold block's register roles differ; block order follows the profile
void __fastcall IMetaGetCallSiteInfo(tagCILMETASCOPE *scope, unsigned long token, unsigned *a3,
                                     unsigned *a4, unsigned *a5, int *a6, int *a7,
                                     unsigned **const a8, unsigned **const a9, tagCORSIG ***const a10,
                                     int a11, int *a12)
{
    tagCORSIG *ret;
    tagCORSIG *t;
    unsigned tkParent;
    const unsigned char *sig;
    unsigned long cbSig;
    int nargs, hasThis;
    unsigned long used, left;
    long hr;
    unsigned generic;

    if (IMetaIsMethodToken(scope, token)) {
        unsigned type = token & 0xff000000;
        if (type == TK_MethodDef) {
            hr = scope->import->GetMethodProps(token, &tkParent, 0, 0, 0, 0, &sig, &cbSig, 0, 0);
            if (hr < 0)
                VERIFY_AT(0x10eb, 0);
        } else if (type == TK_MemberRef) {
            hr = scope->import->GetMemberRefProps(token, &tkParent, 0, 0, 0, &sig, &cbSig);
            if (hr < 0)
                VERIFY_AT(0x10db, 0);
        } else {
            if (g_103f9990)
                fatal(0x162);
            hr = scope->import->GetMethodSpecProps(token, &generic, 0, 0);
            if (hr < 0)
                VERIFY_AT(0x10e1, 0);
            IMetaGetCallSiteInfo(scope, generic, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12);
            return;
        }
    } else {
        hr = scope->import->GetSigFromToken(token, &sig, &cbSig);
        if (hr < 0)
            VERIFY_AT(0x10fb, 0);
    }
    used = IMetaGetSigInfo(scope, sig, cbSig, a4, a5, &ret, a3, &nargs, &hasThis, a11, a12);
    left = cbSig - used;
    if (a6)
        *a6 = nargs;
    if (a7)
        *a7 = hasThis;
    if (a8 && a9) {
        int first = 0;
        int i;
        *a8 = (unsigned *)getmem(a11, (hasThis + nargs) * 4);
        *a9 = (unsigned *)getmem(a11, (hasThis + nargs) * 4);
        if (a10)
            *a10 = (tagCORSIG **)getmem(a11, (hasThis + nargs) * 4);
        if (hasThis != 0) {
            (*a8)[0] = 0xc;
            (*a9)[0] = 4;
            if (a10) {
                t = (tagCORSIG *)getmem(a11, 0xa);
                t->data[0] = sub_1013d0b0(scope, tkParent) ? 0x11 : 0x12;
                t->size = CorSigCompressToken(tkParent, &t->data[1]) + 1;
                (*a10)[0] = t;
            }
            first = 1;
        }
        for (i = first; i < nargs && left != 0; i++) {
            t = 0;
            unsigned long u = IMetaGetTypeSig(sig + used, left, &t, a11);
            if (left < u)
                VERIFY_AT(0x1057, 0);
            left -= u;
            used += u;
            IMetaConvertCorElemType(scope, t->data, t->size, &(*a8)[i], &(*a9)[i], a12);
            if (a10)
                (*a10)[i] = t;
        }
        if (i != nargs || left != 0)
            VERIFY_AT(0x1060, 0);
    }
}
