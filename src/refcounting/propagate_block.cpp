#include "ref_analysis.h"
extern const unsigned long RegAttrib[];
class RefCounting {
    void PropagateRefLifetimesBB(tagFUNC *, tagBLOCK *);
    void PropagateRefLifetimeInstr(tagFUNC *, Tuple *);
    void PropagateRefLifetimeLeaf(Tuple *, Tuple *, Tuple *);
};

// @ 0x1008c300 open 92% inline: the original pushes unused argument slots for both propagation calls; this build passes func and t.
void RefCounting::PropagateRefLifetimesBB(tagFUNC *func, tagBLOCK *block)
{
    for (Tuple *t = block->marker->next; t != block->last; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        for (Tuple *src = t->src; src; src = src->next) {
            if ((((1u << src->kind) & 0x66) &&
                !(src->kind == KIND_REG && src->reg && src->reg->kind == 1 && (RegAttrib[src->reg->reg] & 4)))
                || t->opcode == 0x529) {
                Tuple *def = src->ud_link;
                if (def && hasLifetime(def))
                    PropagateRefLifetimeLeaf(src, def, t);
            }
        }
        PropagateRefLifetimeInstr(func, t);
    }
}
