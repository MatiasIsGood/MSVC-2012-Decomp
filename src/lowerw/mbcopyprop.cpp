// Trying to replace a multi-byte copy propagation by an equivalent-symbol store.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(flags)
CHECKED_READ(field_28)

struct tagBV;
struct tagSYM {
    char pad_0[0xc];
    void *field_c;
    char pad_10[0x14];
    void *field_24;
    void *field_28;
};
extern int FWvmSafe;
extern __declspec(thread) int tls_0[];
extern int tls_index;
extern int g_dcec;

void __fastcall SbvSetBit(tagBV *bv, int bit);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, unsigned type, unsigned low, unsigned size);
Tuple *__fastcall UnlinkDst(Tuple *t, Tuple *dst);
void __fastcall ReplaceDstMemOpt(Tuple *t, Tuple *dst, Tuple *value);
void __fastcall Remove(Tuple *t);

// @ 0x101b41a0 open 59% other: a 415-byte profile-driven function with two BV liveness passes and a cold area; not reduced to source
int __fastcall WvmTryMBCopyProp(Tuple *t, tagBV *bv, int flag)
{
    (void)flag;
    int *state = (int *)((char *)*(char **)(*(char **)tls_index + 0x2c) + 0xdcec);
    if (!*state)
        return 0;
    if (FWvmSafe)
        return 0;
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    if (Read_kind(src) != 2 || Read_kind(dst) != 2)
        return 0;
    Tuple *prev = (Tuple *)t->prev;
    tagSYM *dstSym = (tagSYM *)dst->sym;
    if (!(Read_flags(prev) & 1))
        return 0;
    Tuple *other = prev->dst;
    if (!other || Read_kind(other) != 2)
        return 0;
    tagSYM *otherSym = (tagSYM *)other->sym;
    if (((otherSym->field_c && ((unsigned)otherSym >> 12) & 0x1f) == 6))
        return 0;
    if ((((unsigned)otherSym >> 12) & 0x1f) == 7)
        return 0;
    if (otherSym->field_24 != dstSym->field_24 || dstSym->field_24 != ((tagSYM *)src->sym)->field_24)
        return 0;
    if (otherSym->field_c != ((tagSYM *)src->sym)->field_c ||
        Read_field_28(otherSym) != ((tagSYM *)src->sym)->field_28)
        return 0;
    if ((t->block && *(int *)((char *)t->block + 0x1c) & 0x100))
        return 0;
    if (!t->block || !(*(int *)((char *)t->block + 0x1c) & 0x4000))
        return 0;
    if (otherSym->field_c) {
        if (((tagSYM *)src->sym)->field_24 == otherSym->field_24) {
            if (!((tagSYM *)src->sym)->field_c)
                return 0;
            if (!(*(unsigned char *)((char *)src + 9) & 2)) {
                SbvSetBit(bv, *(int *)((char *)((tagSYM *)src->sym)->field_c + 0x20));
            }
        }
    }
    return 0;
}
