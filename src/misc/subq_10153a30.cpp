// @ 0x10153a30 open 71% other: the 2012 body is restructured against 2005 CgiCheckForLargeTypeCoverage (range-checked equiv chain, extra locals, profile block order)
// Does the set of equivalent syms cover the whole of the base type with 8-byte pieces of fp/xmm type?
// Returns 8 when so (and sets *flag), else 0. The 2005 compiler has it as CgiCheckForLargeTypeCoverage.
struct tagSYM {
    unsigned ty;                                    // 0x00
    struct tagType *field_4;                         // 0x04
    char field_8[4];
    tagSYM *base;                                   // 0x0c
    tagSYM *equivNext;                              // 0x10
    char field_14[0x10];
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char field_2c[4];
    unsigned char alignCode;                        // 0x30
};

struct tagType {
    char field_0[0x3f];
    unsigned char field_3f;                         // 0x3f, bit 0x40 tested
};

struct tagBV;
tagBV *__fastcall FbvCreate(int pool, unsigned long bits);
void __fastcall FbvSetBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall BvFreePbv(tagBV *bv);

struct Module {
    char field_0[0x363];
    unsigned char field_363;
};
extern __declspec(thread) Module *tls_850;
extern __declspec(thread) char tls_8[];
static __forceinline Module *State_850()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(Module **)(state + 0x848);
}

int __fastcall MscCheckForLargeTypeCoverage(tagSYM *base, int *flag)
{
    tagBV *bv = FbvCreate(9, base->size);
    char align = base->alignCode;
    int cover = 0;
    int allX87 = 1;
    tagSYM *s = base;
    int alignMask = 2 << (align - 1);

    if (base->base != base)
        return 0;
    if (base->field_4 != 0)
        allX87 = (base->field_4->field_3f & 0x40) != 0;
    do {
        if (s->size == base->size &&
            ((State_850()->field_363 >= 3 && (s->ty & 0xf000) == 0xd000) ||
             (State_850()->field_363 >= 2 && (s->ty & 0xf000) == 0xc000))) {
            if (flag != 0)
                *flag = 0;
            BvFreePbv(bv);
            return s->size;
        }
        if (s->size == 8 && (s->ty >> 12) != 6 && (s->ty >> 12) != 7 &&
            ((s->offset + alignMask) & 7) == 0) {
            int o;
            if ((s->ty >> 12) != 5)
                allX87 = 0;
            cover++;
            for (o = s->offset; o < s->offset + s->size; o++)
                FbvSetBit(bv, o);
        }
        s = s->equivNext;
    } while (s != 0);
    if (cover > 0 && base->size > 0) {
        int o;
        for (o = 0; o < base->size; o++)
            if (!FbvTestBit(bv, o)) {
                cover = 0;
                break;
            }
    }
    if (flag != 0)
        *flag = allX87;
    BvFreePbv(bv);
    return -(cover != 0) & 8;
}
