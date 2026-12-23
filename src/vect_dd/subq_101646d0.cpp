#include "vect.h"

struct tagSYM {
    char field_0[0x18];
    Tuple *definition;   // 0x18
};

struct tagBLOCK {
    tagBLOCK *next;      // 0x00
    char field_4[0x18];
    Tuple *first;        // 0x1c
    Tuple *last;         // 0x20
};

class DataDependence {
    static bool DD_MarkSecondaryIVCode(tagBLOCK *, Tuple *);
    static void DD_PossiblyConvertPointerToArray(Tuple *, Tuple *, tagBLOCK *, Tuple *, tagBLOCK *);
    static Tuple *DD_ConvertPointersToArrays(tagFUNC *, Tuple *);
};

static __forceinline VectInfo *LoopInfo(Tuple *loop)
{
    return (VectInfo *)loop->field_3c;
}

static __forceinline tagBLOCK *MarkerBlock(Tuple *marker)
{
    return (tagBLOCK *)marker->field_28;
}

static __forceinline unsigned char getKind(Tuple *t)
{
    return t->kind;
}

static __forceinline tagBLOCK *NextStatement(tagBLOCK *block)
{
    Tuple *stmt = block->last->prev;
    return getKind(stmt) == 0x1f ? MarkerBlock(stmt->next) : block->next;
}

static __forceinline int kindMask(unsigned char kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *symbolDefinition(Tuple *operand)
{
    if (!kindMask(operand->kind))
        return 0;
    return operand->sym->definition;
}

// @ 0x101646d0 open 90% layout: profile-driven block order (handlers + NextStatement rare branch are cold) and regalloc
Tuple *DataDependence::DD_ConvertPointersToArrays(tagFUNC *, Tuple *loop)
{
    if (LoopInfo(loop)->inner)
        return LoopInfo(loop)->sibling;
    tagBLOCK *header = MarkerBlock(LoopInfo(loop)->firstMarker)->next;
    if (!DD_MarkSecondaryIVCode(header, loop))
        return LoopInfo(loop)->sibling;
    tagBLOCK *end = MarkerBlock(LoopInfo(loop)->endMarker);
    for (tagBLOCK *block = MarkerBlock(LoopInfo(loop)->firstMarker); block != end;
         block = NextStatement(block)) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->opcode == 0x512) {
                if (t->dst->kind == 6 && kindMask(t->dst->src->kind)) {
                    if (!symbolDefinition(t->dst->src))
                        DD_PossiblyConvertPointerToArray(t->dst, t, block, loop, header);
                }
            } else if (t->opcode == 0x510) {
                if (t->src->kind == 6 && kindMask(t->src->src->kind)) {
                    if (!symbolDefinition(t->src->src))
                        DD_PossiblyConvertPointerToArray(t->src, t, block, loop, header);
                }
            }
        }
    }
    return LoopInfo(loop)->sibling;
}
