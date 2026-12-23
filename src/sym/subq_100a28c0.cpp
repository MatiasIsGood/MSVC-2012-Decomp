// @ 0x100a28c0 open 73%
// SymCmpSym (sym.obj): the total order on symbols. Shape from the 2005 source (c2/sym.c:885);
// field offsets from the 2012 listing.
#include <intrin.h>

extern "C" unsigned long _tls_index;

struct Tuple;
class TupleType {
public:
    unsigned bits;
    int IsCompatibleWith(TupleType other) const;
};
struct tagSSR {
    char field_0[0x18];
    int offset;             // 0x18
    char field_1c[0xc];
    unsigned key;           // 0x28
};
struct tagFUNC {
    char field_0[0x54];
    signed char localBias;  // 0x54
    signed char paramBias;  // 0x55
};
struct tagSYM {
    TupleType ty;           // 0x00
    tagSSR *ssr;            // 0x04
    unsigned char kind;     // 0x08
    char field_9[3];
    tagSYM *base;           // 0x0c
    char field_10[0x10];
    unsigned key;           // 0x20
    int size;               // 0x24
    int offset;             // 0x28
    union { Tuple *leaf; int frameOff; };   // 0x2c
};

struct ThreadState {
    char pad_0[0xdccc];
    tagFUNC *function;      // 0xdccc
};

int __fastcall CmpLeafs(Tuple *, Tuple *);

enum {
    SK_REG = 1,
    SK_ILLEGAL = 3,
    SK_TA = 4,
    SK_PARAM = 5,
    SK_AUTO = 6,
    SK_COMPLEX = 0xd
};

int __fastcall SymCmpSym(tagSYM *a, tagSYM *b)
{
    unsigned char ka, kb;

    if (a == b)
        return 0;
    if (a == 0)
        return -1;
    if (b == 0)
        return 1;
    ka = a->kind;
    if (ka == SK_COMPLEX) {
        if (b->kind == SK_COMPLEX)
            return CmpLeafs(a->leaf, b->leaf);
        return -1;
    }
    kb = b->kind;
    if (kb == SK_COMPLEX)
        return 1;
    if (ka == SK_ILLEGAL || ka == SK_REG) {
        if (kb != SK_ILLEGAL && kb != SK_REG)
            return -1;
        return a->key < b->key ? -1 : 1;
    }
    if (kb == SK_ILLEGAL || kb == SK_REG)
        return 1;
    if (ka == SK_TA || kb == SK_TA)
        return -1;
    if (a->size != b->size)
        return a->size >= b->size ? 1 : -1;
    if (!a->ty.IsCompatibleWith(b->ty))
        return a->ty.bits < b->ty.bits ? -1 : 1;
    if ((ka == SK_AUTO || ka == SK_PARAM) && (a->base->field_9[0] & 0x20) &&
        (kb == SK_AUTO || kb == SK_PARAM) && (b->base->field_9[0] & 0x20)) {
        tagSYM *ba = a->base;
        tagSYM *bb = b->base;
        tagFUNC *fn = ((ThreadState *)((char **)__readfsdword(0x2c))[_tls_index])->function;
        int oa, ob;
        unsigned ua, ub;

        oa = (ka == SK_AUTO || ka == SK_PARAM) ? ba->ssr->offset : ba->frameOff;
        oa += a->offset;
        ob = (kb == SK_AUTO || kb == SK_PARAM) ? bb->ssr->offset : bb->frameOff;
        ob += b->offset;
        ua = (unsigned)(oa + (ka == SK_PARAM ? fn->paramBias : fn->localBias));
        ub = (unsigned)(ob + (kb == SK_PARAM ? fn->paramBias : fn->localBias));
        if (ua == ub)
            return 0;
        return ua < ub ? -1 : 1;
    }
    if (a->offset != b->offset)
        return a->offset >= b->offset ? 1 : -1;
    {
        unsigned xa = a->base->ssr->key;
        unsigned xb = b->base->ssr->key;
        if (xa == xb)
            return 0;
        return xa < xb ? -1 : 1;
    }
}
