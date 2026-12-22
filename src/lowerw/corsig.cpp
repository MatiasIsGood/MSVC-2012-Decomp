// CORSIG (CLR signature) helpers in lowerw.obj.
#include "fleet/lowerw_s007.h"
#include <string.h>
#include "accessors.h"

CHECKED_READ(field_34)
CHECKED_READ(token_4d)

CHECKED_READ(kind)

unsigned char *__fastcall WvmCorsigGetNextElement(unsigned char *);
extern "C" void *__fastcall WvmCorsigSkipCMod(unsigned char *);
extern "C" void __fastcall WvmWriteCEEType(char *sig, void *data);
extern "C" tagCORSIG *__fastcall ModGetCorSig(void *mod);

// A signature blob: a 4-byte length followed by that many bytes.
// The public name tagCORSIG is used for this type so mangled names match.
struct tagCORSIG {
    int length;
    unsigned char data[1];
};
typedef tagCORSIG SigBlob;

// The start of a CORSIG, enough for the field these functions set.
struct CorsigHeader {
    unsigned field_0;
    unsigned char field_4;
};

// A symbol as seen by these helpers. The name is the public type name.
struct tagSYM {
    char field_0[4];
    void *field_4;                                      // module
    char field_8[2];
    unsigned char field_a;                              // flags
    char field_b[0x11];
    unsigned flags_20;
    char pad[0x13];
    unsigned char field_34;
    char pad2[0x18];
    unsigned token_4d;
};

unsigned char *__fastcall WvmCorsigGetNextElement(unsigned char *p);   // corsig_next.cpp

// @ 0x101f2f60 open frame: the original has two ECX home slots and EBP locals; plain source differs in stack layout
tagCORSIG *__fastcall WvmGetAddrOfSig(tagCORSIG *sig, int flag)
{
    SigBlob *blob = (SigBlob *)sig;
    SigBlob *out = (SigBlob *)getmem(0, blob->length + 5);
    out->length = blob->length + 1;
    unsigned char *skipped = (unsigned char *)WvmCorsigSkipCMod(blob->data);
    int prefix = (int)(skipped - blob->data);
    out->data[prefix] = (unsigned char)(flag ? 0x10 : 0xf);
    if (prefix > 0) {
        memcpy(out->data, blob->data, prefix);
        memcpy(out->data + prefix + 1, skipped, blob->length - prefix);
    }
    return (tagCORSIG *)out;
}

// @ 0x101f3070 open 83% frame: the original has an EBP frame with a flag byte in it; plain source keeps the flag in a register
tagCORSIG *__fastcall WvmGetCorsigFromSymbol(tagSYM *sym, unsigned char flag)
{
    tagMOD *mod = (tagMOD *)sym->field_4;
    tagCORSIG *sig = 0;
    if (mod && (sym->flags_20 & 0x2000000)) {
        sig = ModGetCorSig(mod);
        if (flag && !(sym->field_a & 0x40) && (sym->flags_20 & 0x1000000))
            sig = WvmGetAddrOfSig(sig, 1);
    } else if (Read_field_34(sym) == 1 && (sym->flags_20 & 0x200000)) {
        int token_type = (!(sym->field_a & 0x40) && !(sym->flags_20 & 0x1000000)) ? 0xf : 0x10;
        sig = IMetaGetTypeSigFromToken(mod, Read_token_4d(sym), 1, (CorElementType)token_type);
    }
    return sig;
}

// @ 0x101f3130 open frame: the original aligns the stack and homes ECX; plain source has no frame
tagCORSIG *__fastcall WvmGetRetTypeFromFnptrSig(SigBlob *sig)
{
    unsigned char *end = (unsigned char *)sig + sig->length + 4;
    unsigned char *p = (unsigned char *)WvmCorsigSkipCMod(sig->data);
    if (*p != 0x1b)
        return 0;
    unsigned char *begin = WvmCorsigGetNextElement(p) + 1;
    unsigned char *after = begin + WvmCorsigCompressedDataSize(begin);
    unsigned char *q = after;
    if (after >= end)
        return 0;
    unsigned char c = *after;
    int flag = 1;
    if (c >= 0xf && c > 0x10 && c != 0x1b) {
        int d = c - 0x1f;
        if (d > 1)
            flag = 0;
        else {
            q = WvmCorsigGetNextElement(after);
            flag = 0;
        }
    }
    int len = flag ? (int)(q - after) : (int)(end - q);
    unsigned char *src = flag ? begin : after;
    SigBlob *out = (SigBlob *)getmem(0, len + 5);
    out->length = len;
    memcpy(out->data, src, len);
    return (tagCORSIG *)out;
}

// @ 0x101f2fe0 open 80% frame: the original has an EBP frame with four callee-saved registers; plain source uses fewer
tagCORSIG *__fastcall WvmGetCorsigFromLeafTuple(Tuple *t)
{
    unsigned mask = 1u << Read_kind(t);
    Tuple *src = t->src;
    void *src_sym = *(void **)((char *)src + 0x18);
    if ((mask & 6) && src_sym) {
        Tuple *v = *(Tuple **)((char *)src_sym + 0x30);
        mask = 1u << Read_kind(v);
        if (!(mask & 0x180)) {
            int is_three = (Read_kind(v) == 3);
            tagSYM *sym = *(tagSYM **)((char *)v->src + 0x24);
            tagCORSIG *sig = WvmGetCorsigFromSymbol(sym, (unsigned char)is_three);
            if (!sig) {
                sig = (tagCORSIG *)getmem(8, 5);
                ((CorsigHeader *)sig)->field_0 = 1;
                WvmWriteCEEType((char *)sig + 4, &v->type);
                if (is_three)
                    sig = WvmGetAddrOfSig(sig, 0);
            }
            return sig;
        }
    }
    return 0;
}
