#include "ref_analysis.h"
extern const unsigned long RegAttrib[];
class RefCounting {
    void PropagateRefLifetimesBB(tagFUNC *, tagBLOCK *);
    void PropagateRefLifetimeInstr(tagFUNC *, Tuple *);
    void PropagateRefLifetimeLeaf(Tuple *, Tuple *, Tuple *);
};

// @ 0x1008c300 forced 0,1,2,3,4,5,10,16,17,18,19,20,21,6,11,12,13,14,15,7,8/9; conv ?PropagateRefLifetimeLeaf@RefCounting@@AAEXPAVTuple@@00@Z dead=3; conv ?PropagateRefLifetimeInstr@RefCounting@@AAEXPAUtagFUNC@@PAVTuple@@@Z dead=1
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
