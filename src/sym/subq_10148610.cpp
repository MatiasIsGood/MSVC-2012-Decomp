// @ 0x10148610 open 35%
// Finding the view of a symbol's variable with a given type, size and offset (sym.obj).

struct tagSYM {
    unsigned type;                  // 0x00
    tagSYM *next;                   // 0x04
    unsigned char kind;             // 0x08
    unsigned char pad_9[3];
    tagSYM *base;                   // 0x0c
    tagSYM *equivNext;              // 0x10
    unsigned char pad_14[0x10];
    unsigned size;                  // 0x24
    long offset;                    // 0x28
};

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

extern tagSYM *g_103ea52c;
extern __declspec(thread) int tls_123f4;

#define CLS_OF(ty) (((ty) >> 12) & 0x1f)

tagSYM *__fastcall SymFindEquiv(tagSYM *s, TupleType ty, unsigned long size, long offset, tagSYM **pprev)
{
    tagSYM *base = s->base;
    tagSYM *p;
    tagSYM *prev;
    tagSYM *next;

    if (base->kind == 1) {
        for (p = base->base; size * 8 - p->size != 0 || offset * 8 != p->offset; p = p->equivNext)
            ;
        return p;
    }
    if (size == 0) {
        unsigned best = 0;
        tagSYM *hit = 0;

        for (p = base, prev = base; p != 0; p = next) {
            unsigned pc;
            if (p->offset == offset && best <= (unsigned)p->size &&
                ((pc = CLS_OF(p->type)) == 6 || pc == 7)) {
                hit = p;
                best = p->size;
            }
            next = p->equivNext;
            if (next == 0 || next->offset < offset) {
                if (hit == 0)
                    break;
                return hit;
            }
        }
        if (pprev != 0)
            *pprev = p;
        return 0;
    }
    for (p = base, prev = base; p != 0; p = next) {
        if (p->offset == offset && p->size == (int)size) {
            if (((p->type ^ ty.bits) & 0xfff) == 0) {
                unsigned pc = CLS_OF(p->type);
                if (tls_123f4 == 0)
                    return p;
                if ((CLS_OF(ty.bits) == 6 || CLS_OF(ty.bits) == 7) == (pc == 6 || pc == 7))
                    return p;
            }
        }
        next = p->equivNext;
        if (next == 0 || next->offset < offset)
            break;
    }
    {
        tagSYM *ssr = base->base;
        if (ssr != 0 && ssr->kind == 1 && (ssr->type & 0x1f000) == 0xd000 &&
            (ssr->type & 0x200000) != 0 && base->offset == offset &&
            (CLS_OF(ty.bits) == 3 || CLS_OF(ty.bits) == 4))
            return base;
    }
    if (pprev != 0)
        *pprev = p;
    return 0;
}
