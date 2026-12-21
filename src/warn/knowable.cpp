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

// @ 0x101029b0 open 96% layout: with counts entry=1000 bi@1.0=0:0:0 bi@29.0=0:0:0 bi@61.0=0:0:0 fill, speed off and headmerge L8#1 off the loops stay top-tested and every instruction of the entry and of the first two masks stands as in the original; what is left: under that profile c2 folds the null test of at on the path that found the destination and sends the label exit straight to the return, where the original shares one block with a redundant `test edx, edx`; the plain build rotates the loops, copies the literal test to the back edge and pads the frame
// The first mask of WrnKnowableValueAnalysis takes the kind and the second the operand: so the two shift the seed
// separately, as their original does, and share the load of the kind.
static __forceinline unsigned kindOfMask(unsigned char kind, unsigned mask)
{
    unsigned bits = (1u << kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

int WrnKnowableValueAnalysis(Tuple *value, Tuple *at, __int64 &result, unsigned depth)
{
    do {
        unsigned char kind = value->kind;
        if (kind == 7) {
            result = ((IntegerLiteral *)value)->value;
            return 1;
        }
        if (!depth)
            return 0;
        if (kindOfMask(kind, 6) && value->sym->definition) {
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
