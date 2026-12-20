#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *definition;
};
int SduTreeQuerySideEffect(Tuple *);

static __forceinline bool HasDefinition(Tuple *operand)
{
    return ((1u << operand->kind) & 6) && operand->sym->definition;
}

// @ 0x100b9d40 forced 0,1,2,5,16,17,10,13,14,11,12,3,4,6,7,8,9,15; speed off; reg t227 ecx; reg s6 edx; spill t233
int SduTreeQuerySideEffect2(Tuple *t)
{
    if ((1u << t->kind) & 0xffe) {
        if (HasDefinition(t))
            return SduTreeQuerySideEffect(t->sym->definition);
        if (t->kind == 6 && t->src && HasDefinition(t->src))
            return SduTreeQuerySideEffect(t->src->sym->definition);
    } else {
        for (Tuple *src = t->src; src; src = src->next)
            if (SduTreeQuerySideEffect2(src))
                return 1;
    }
    return 0;
}

// @ 0x101a72e0 forced 0,2,6,7,9,14,15,10,13,3,4,5,17,18,19,11,12,16,1,8; speed off; reg t201 ecx; spill t204
int SduTreeHasSideEffect(Tuple *t)
{
    if (!t)
        return 0;
    for (Tuple *dst = t->dst; dst; dst = dst->next)
        if (dst->kind != KIND_REG || dst->reg->kind != 3)
            return 1;
    for (Tuple *src = t->src; src; src = src->next)
        if (HasDefinition(src) && SduTreeHasSideEffect(src->sym->definition))
            return 1;
    return Tuple::QuerySideEffectHelper(t, 1);
}

// @ 0x1005fd20 open 91% regalloc: a read barrier after the first intrinNum gives movzx but loses the shared kind load; caching kind explicitly eliminates the repeated comparison
int SduHasMballo(Tuple *t, int depth)
{
    if (t->kind == 0x12 && t->intrinNum == 0xdf)
        ++depth;
    if (t->kind == 0x12 && t->intrinNum == 0xde) {
        if (!depth)
            return 1;
        --depth;
    }
    for (Tuple *src = t->src; src; src = src->next)
        if (HasDefinition(src) && SduHasMballo(src->sym->definition, depth))
            return 1;
    return 0;
}

// @ 0x10061010 open 82% frame: omits the local word and keeps the destination symbol in edi across the second operand checks
Tuple *SduTreeRoot(Tuple *t)
{
    for (;;) {
        Tuple *dst = t->dst;
        if (!dst || !HasDefinition(dst))
            return t;
        Tuple *other = dst->next;
        if (other && !(((1u << other->kind) & 0xffe) && (other->operandFlags & 0x80))
                  && other->kind != KIND_PAS && other->kind != 0xa)
            return t;
        t = Tuple::FindUseSym(t, dst->sym, 0);
    }
}

// @ 0x10184cf0 open 80% frame: no local word and the register-kind check folds the later definition kind mask
int SduCheckSafeToRemove(Tuple *t, Tuple *skip)
{
    for (Tuple *dst = t->dst; dst; dst = dst->next) {
        if (skip && dst == skip)
            continue;
        if (dst->kind == KIND_PAS || dst->kind == 0xa)
            continue;
        if (dst->kind != KIND_REG)
            return 0;
        if (dst->sym->kind == 1)
            continue;
        if (!skip || !HasDefinition(dst) || Tuple::FindUseSym(t, dst->sym, 0)->opcode != 0x577)
            return 0;
    }
    return 1;
}
