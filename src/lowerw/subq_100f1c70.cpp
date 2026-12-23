// @ 0x100f1c70 open 73% layout: the whole-body reconstruction follows the 2005 source of the same function (symref opcode dispatch 0x545/0x553/0x52c/0x52d/0x510/0x525, indir base/intrinsic check 0xba7/0xba5, CORSIG copy via getmem/memcpy, codeaddr IMetaGetTypeSigFromToken, dataaddr ModGetCorSig/WvmGetAddrOfSig); the original has 342 of 530 bytes in a profile cold area and an ebp frame with one local that our build does not create (ours 452 bytes all hot), and c2 assigns registers differently
#include "decls.h"
#include <string.h>
#include <intrin.h>

// Thread state: the module pointer at 0x850 (same layout as warning_levels.cpp).
extern "C" unsigned long _tls_index;
struct ThreadState {
    char pad[0x850];
    tagMOD *mod;
};
static tagMOD *TlsMod()
{
    return ((ThreadState *)((char *)__readfsdword(0x2c) + _tls_index * 4))->mod;
}

// Tuple and symbol fields read here, at the offsets the original code shows.
struct tagSYMBOL {
    char field_0[4];        // 0
    tagMOD *mod;            // 4
    char field_8[0x10];     // 8
    Tuple *definition;      // 0x18
    unsigned flags_20;      // 0x20
    char field_24[0x30];    // 0x24
    void *field_54;         // 0x54: has the metadata token at +0x10
};
struct TupleX {
    void *vtable;           // 0
    TupleX *next;           // 4
    int opcode;             // 8
    unsigned char kind;     // c
    unsigned char flags;    // d
    unsigned char field_e, condition;
    unsigned type;          // 10
    int field_14;           // 14
    TupleX *prev;           // 18
    void *block;            // 1c
    unsigned short line, field_22;
    tagSYMBOL *sym;         // 24
    int field_28;           // 28
    int field_2c;           // 2c
    TupleX *src;            // 30
    TupleX *dst;            // 34
    int field_38;           // 38
    int field_3c;           // 3c
    int field_40, field_44;
    unsigned short intrinNum;   // 48
    unsigned short field_4a;
};
struct TokenHolder { char field_0[0x10]; unsigned token; };

// A signature blob: a 4-byte length followed by that many bytes (as in corsig.cpp).
struct tagCORSIG {
    int length;
    unsigned char data[1];
};

tagCORSIG *__fastcall WvmGetTypeSigSymSrc(Tuple *);
tagCORSIG *__fastcall WvmGetTypeSigIntrinsic(Tuple *, int, int);
tagCORSIG *__fastcall ModGetCorSig(tagSYMBOL *, int);
tagCORSIG *__fastcall WvmGetAddrOfSig(tagCORSIG *, int);
unsigned char *__fastcall WvmCorsigSkipCMod(tagCORSIG *);

tagCORSIG *__fastcall WvmGetTypeSigOperand(Tuple *t)
{
    TupleX *x = (TupleX *)t;
    unsigned char k = x->kind;
    TupleX *d = (TupleX *)x->sym->definition;

    if (((1u << k) & 6) && d != 0) {
        unsigned op = d->opcode;
        if (op == 0x545)
            return WvmGetTypeSigCallSrc((Tuple *)d);
        if (op == 0x553)
            return WvmGetTypeSigIntrinsic((Tuple *)d, 1, 0);
        if (op == 0x52c || op == 0x52d || op == 0x510)
            return WvmGetTypeSigSrc((Tuple *)d);
        if (op == 0x525)
            return WvmGetTypeSigSymSrc((Tuple *)d);
        return 0;
    }
    if (k == 6) {
        TupleX *ix = x->src;
        if (ix != 0) {
            if (!(((1u << ix->kind) & 6) && ix->sym->definition != 0))
                return 0;
        }
        TupleX *b = x->dst;
        if (b != 0 && ((1u << b->kind) & 6) && b->sym->definition != 0) {
            TupleX *ib = (TupleX *)b->sym->definition;
            if (ib->opcode == 0x553 && (ib->intrinNum == 0xba7 || ib->intrinNum == 0xba5))
                return WvmGetTypeSigIntrinsic((Tuple *)ib, 0, 1);
        }
        return 0;
    }
    if (k == 2) {
        if ((x->field_28 | x->field_2c) == 0)
            return 0;
        return 0;
    }
    if (k == 7 && (x->flags & 0x80)) {
        tagCORSIG *s = WvmGetTypeSigSymSrc(t);
        if (s == 0)
            return 0;
        unsigned char *p = WvmCorsigSkipCMod(s);
        int n = (int)((unsigned char *)s + s->length + 3 - p);
        tagCORSIG *r = (tagCORSIG *)getmem(0, n + 4);
        memcpy(r->data, p + 1, n);
        r->length = n;
        return r;
    }
    if (k == 4) {
        tagSYMBOL *s = x->sym;
        return IMetaGetTypeSigFromToken(TlsMod(), ((TokenHolder *)s->field_54)->token, 1, (CorElementType)0x1b);
    }
    if (k == 3) {
        tagSYMBOL *s = x->sym;
        tagCORSIG *sig = 0;
        if (s->mod != 0 && (((unsigned char *)s->mod)[0x3f] & 0x20)) {
            sig = ModGetCorSig(s, 1);
            if (sig->length != 1 || s != *(tagSYMBOL **)((char *)s + 0xc)) {
                if (sig->length != 1)
                    return 0;
            }
        }
        tagCORSIG *ss = WvmGetTypeSigSymSrc(t);
        if (ss != 0)
            return WvmGetAddrOfSig(ss, s->flags_20 & 0x1000000);
        return 0;
    }
    return 0;
}

