// @ 0x10197b00 open 89%
// misc.obj: MscIsCopyConstructorForRVO - 1 if `t` copies/passes the return-value
// temporary `sym`; *src then gets the single other object it copies from.
// Guided by the 2005 compiler's source (MSVC-2005-Decomp/c2/misc.c line 2771).
#include "tuple.h"

struct tagSYM {
    TupleType field_0;          // 0
    char field_4[4];
    unsigned char kind;         // 8
    char field_9[3];
    tagSYM *base;               // 0xc
    char field_10[0x14];
    int size;                   // 0x24
    int offset;                 // 0x28
    char field_2c[4];
    Tuple *definition;          // 0x30
};

int __fastcall MscIsCopyConstructorForRVO(Tuple *t, tagSYM *sym, tagSYM **src)
{
    Tuple *l;
    Tuple *base;
    tagSYM *cand;
    int found;

    *src = 0;
    if (t->opcode == 0x525) {
        // t is an assignment through an indirection whose base is `sym`
        if (t->dst->kind == 6) {
            base = t->dst->src;
            if (base->kind == 2 && base->sym == sym) {
                if (t->src->kind == 2) {
                    tagSYM *s = t->src->sym;
                    if (s->kind == 4 && s->offset == 0
                        && (unsigned)s->base->size == (t->type.bits & 0xfff))
                        *src = s->base;
                }
                return 1;
            }
        }
    } else if (t->kind == 0xe) {
        cand = 0;
        found = 0;
        for (l = t->src; l != 0; l = l->next) {
            if (((1 << l->kind) & 6) != 0 && l->sym->definition != 0
                && (l->sym->definition->opcode == 0x50d || l->sym->definition->opcode == 0x50e)) {
                Tuple *a = l->sym->definition->src;
                if (a->kind == 2 && sym == a->sym) {
                    found = 1;
                } else {
                    if (a->kind != 0x12)
                        return found;
                    if (cand != 0)
                        return found;
                    cand = a->sym;
                    if (cand->kind != 4 && cand->kind != 3)
                        return found;
                    if (cand->offset != 0)
                        return found;
                }
            }
        }
        if (found != 0 && cand != 0)
            *src = cand->base;
        return found;
    }
    return 0;
}
