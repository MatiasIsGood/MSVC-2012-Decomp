// First check every source, then remove dead definitions or preserve exception operands.
#include "tuple.h"

struct tagSYM {
    char pad_0[8];
    unsigned char storage;
    char pad_9[0x18 - 9];
    Tuple *def;
};

int __fastcall IsSymRefd(Tuple *t, tagSYM *sym);

// @ 0x101a6130 open 94% layout: the secondary definition walk and except insertion are cold in the original
int __fastcall CanRemoveDeadDef(Tuple *t)
{
    Tuple *first = t->src;
    for (Tuple *src = first; src; src = src->next) {
        if (((1u << src->kind) & 0x7e) && (src->operandFlags & 0x100))
            return 0;
        if (src->kind != 1)
            continue;
        if (!src->reg || src->reg->storage == 1)
            return 0;
        if (src->reg->storage == 2) {
            if (!IsSymRefd(t->prev, src->sym))
                return 0;
        } else {
            Tuple *def = src->sym->def;
            if (def->dst->next)
                return 0;
            for (Tuple *arg = def->src; arg; arg = arg->next) {
                if (((1u << arg->kind) & 0x7e) && (arg->operandFlags & 0x100))
                    return 0;
                if (arg->kind != 1)
                    continue;
                if (arg->reg && arg->reg->storage != 2)
                    return 0;
                if (!IsSymRefd(def->prev, arg->sym))
                    return 0;
            }
        }
    }
    for (Tuple *src = first; src; src = src->next) {
        if (src->kind == 1 && src->reg && src->reg->storage == 1) {
            Tuple *ex = Tuple::MakeExcept(0x577, src->type);
            Tuple::AppendSrc(ex, src);
            Tuple::InsertAfter(t, ex);
        } else if (src->kind == 1 && src->reg->storage == 3)
            Tuple::Remove(src->sym->def, 0);
    }
    return 1;
}
