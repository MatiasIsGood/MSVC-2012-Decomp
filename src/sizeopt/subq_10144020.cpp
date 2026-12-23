// build: ltcg
// Whether every operand of a tuple can be changed to `size` bytes (sizeopt.obj / ssa peephole).
#include "tuple.h"

struct tagSYM {
    char field_0[4];
    tagSYM *base;              // 0x04
    unsigned char kind;        // 0x08
    char field_9[0xf];
    void *field_18;            // 0x18
    struct tagSSR *ssr;        // 0x1c
    char field_20[4];
    int size;                  // 0x24
    char field_28[0x11];
    unsigned char higarb;      // 0x39
};

struct tagSSR {
    char field_0[0x3b];
    unsigned attr;             // 0x3b
};

int __fastcall SzoLeafChangeable(Tuple *t, int n);

// @ 0x10144020 open 67% other: 2012 rewrite with a dense opcode jump table; case set and jump-table order unknown, register roles and block layout differ
int __fastcall SzoInstrChangeable(Tuple *t, int size)
{
    Tuple *dst = t->dst;
    if (dst == 0)
        return 0;
    int bits = 8;
    int ts = t->type.bits & 0xfff;
    if (size < ts) {
        bits = (8 - size) * 8;
        if (!SzoLeafChangeable(dst, 4))
            return 0;
        dst = t->dst;
        if (((1 << dst->kind) & 6) && dst->sym->field_18 != 0) {
            if (bits > dst->sym->higarb)
                return 0;
            bits -= dst->sym->higarb;
        } else {
            if (!(((1 << dst->kind) & 6)))
                return 0;
            tagSYM *sym = dst->sym;
            if (sym == 0)
                return 0;
            tagSYM *base = sym->base;
            if (base == 0)
                return 0;
            if (base->size > 8)
                return 0;
            if (base->ssr != 0) {
                if ((base->ssr->attr & 0x1f) == 6)
                    return 0;
                if (sym->size < (int)(base->ssr->attr >> 8))
                    return 0;
            }
        }
    }
    switch (t->opcode) {
    case 0x52b:
    case 0x530:
    case 0x531:
    case 0x547:
        {
            Tuple *src = t->src;
            return SzoLeafChangeable(src, size) != 0;
        }
    case 0x543:
    case 0x544:
    case 0x545:
    case 0x548:
    case 0x549:
    case 0x54a:
        return SzoLeafChangeable(t->src, size) && SzoLeafChangeable(t->src->next, size);
    case 0x54e: {
        Tuple *src = t->src;
        if (!SzoLeafChangeable(src, size) || src->next->kind != 7)
            return 0;
        return src->next->field_28 + bits <= t->dst->sym->higarb;
    }
    case 0x510:
    case 0x529:
        return 1;
    default:
        return 0;
    }
}
