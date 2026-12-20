#include "analysis_types.h"

struct IntegerLiteral {
    char field_0[0x28];
    __int64 value;
};

static __forceinline unsigned kindMask(Tuple *t, unsigned mask)
{
    unsigned bits = (1u << t->kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

// @ 0x101029b0 open 94% layout: c2 duplicates the literal test at the loop backedge and shares the first two kind masks.
int WrnKnowableValueAnalysis(Tuple *value, Tuple *at, __int64 &result, unsigned depth)
{
    do {
        if (value->kind == 7) {
            result = ((IntegerLiteral *)value)->value;
            return 1;
        }
        if (!depth)
            return 0;
        if (kindMask(value, 6) && value->sym->definition) {
            at = value->sym->definition;
        } else {
            if (!kindMask(value, 0x1e))
                return 0;
            tagSYM *sym = value->sym;
            for (at = at->prev; at && at->kind != KIND_LABEL; at = at->prev) {
                if (!(at->flags & TUPLE_IS_INSTR))
                    continue;
                Tuple *dst = at->dst;
                while (dst && (!kindMask(dst, 0x1e) || dst->sym != sym))
                    dst = dst->next;
                if (dst)
                    break;
                for (Tuple *src = at->src; src; src = src->next)
                    if (src->kind == 3 && src->sym == sym)
                        return 0;
            }
            if (!at || at->kind == KIND_LABEL)
                return 0;
        }
        if (!at || !(at->flags & TUPLE_IS_INSTR))
            return 0;
        switch (at->opcode) {
        case 0x510: case 0x514:
            value = at->src;
            --depth;
            break;
        default:
            return 0;
        }
    } while (true);
}
