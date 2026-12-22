// Constant folding of byte swaps.
// build: /Oi
#include <intrin.h>
#include "globopt.h"
#include "accessors.h"

CHECKED_READ(field_20)

extern void SymSetSyDef(tagSYM *sym, Tuple *t);

// @ 0x101c3410 open other: register allocation after MakeUnary keeps dst in esi and the result in eax; the original keeps dst in esi and the result in edx
Tuple *GoptFoldByteSwap(Tuple *t)
{
    Tuple *src = ((Tuple *)t->src->field_24)->prev->src;
    if (src->kind != 7)
        return 0;
    Tuple *c = Tuple::MakeIntConst(src->type, 0);
    switch (t->field_48) {
    case 0x347:
        *(unsigned short *)&c->field_28 = _byteswap_ushort((unsigned short)src->field_28);
        break;
    case 0x348:
        c->field_28 = _byteswap_ulong((unsigned)src->field_28);
        break;
    default:
        c->field_28 = _byteswap_ulong((unsigned)src->field_2c);
        c->field_2c = _byteswap_ulong((unsigned)src->field_28);
        break;
    }
    Tuple *dst = t->dst;
    Tuple::UnlinkDst(t, dst);
    Tuple *r = Tuple::MakeUnary(0x510, t->type, dst, c, Tuple::InsertAfter, t);
    if (((1u << dst->kind) & 6) != 0) {
        tagSYM *sym = (tagSYM *)dst->field_24;
        if (*(void **)((char *)sym + 0x18)) {
            if (!*(void **)((char *)sym + 0x10)) {
                *(Tuple **)((char *)sym + 0x18) = r;
            } else {
                SymSetSyDef(sym, r);
                return r;
            }
        }
    }
    return 0;
}

// @ 0x101c34e0 open 90% other: the build spills the source operand and computes the wide-string length with a different loop shape
Tuple *GoptFoldConstantWcslen(Tuple *t)
{
    Tuple *p = (Tuple *)t->src->field_24;
    tagSYM *sym2 = (tagSYM *)p->prev->src->field_24;
    tagWcstr *cs = (tagWcstr *)sym2->field_c;
    tagSYMBOL *sym = (tagSYMBOL *)cs->field_4;
    if (!(Read_field_20(sym) & 0x480) || !SsrIsInConst(sym))
        return t;
    tagWcstr *wc = (tagWcstr *)sym->field_37;
    tagWcsData *d = (tagWcsData *)wc->field_4;
    int one = 1;
    if (d->field_0 != one || d->field_1a != one || d->field_4 != 0)
        return t;
    unsigned short len = d->field_c;
    unsigned short *data = &d->field_e;
    if (d->field_8 == 6)
        data = (unsigned short *)d;
    else if (len != 1 && len != 2 && len != 3 && len != 4)
        return t;
    Tuple *arg = (Tuple *)sym2;
    if (len <= (unsigned)arg->field_28)
        return t;
    unsigned short *s = data + ((unsigned)arg->field_28 >> 1);
    for (unsigned n = len - (unsigned)arg->field_28; n; --n, ++s) {
        if (*s == 0)
            break;
        ++one;
    }
    Tuple *c = Tuple::MakeIntConst(t->type, one - 1);
    Tuple *dst = t->dst;
    Tuple::UnlinkDst(t, dst);
    Tuple *r = Tuple::MakeUnary(0x510, t->type, dst, c, Tuple::InsertAfter, t);
    if (((1u << dst->kind) & 6) != 0) {
        tagSYM *sym3 = (tagSYM *)dst->field_24;
        if (*(void **)((char *)sym3 + 0x18)) {
            if (*(void **)((char *)sym3 + 0x10))
                SymSetSyDef(sym3, r);
            else
                *(Tuple **)((char *)sym3 + 0x18) = r;
        }
    }
    GoptUnlinkAndFreeArgs(t);
    GoptRemove(t);
    return r;
}
