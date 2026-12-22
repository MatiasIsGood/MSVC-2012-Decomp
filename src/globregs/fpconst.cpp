// build: /GS /Oy
// Rebuild a floating-point constant load as an integer move, folding a matching use.
#include "tuple.h"

union tagYMMVALTYPE {
    unsigned words[8];
    double lanes[4];
};
struct tagSYM {
    char pad_0[0x18];
    Tuple *definition;
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;
    Tuple *end;
};
struct BlockList {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char pad_0[8];
    BlockList *blocks;
};

struct PerThread {
    char pad_8[0xdd20];
    int field_dd28;
};
struct ThreadBlock {
    char pad_0[8];
    PerThread state;
};
extern __declspec(thread) ThreadBlock tls_0;
extern TupleType g_103e7938;
int __fastcall MscIsFloatOrVectorConstant(Tuple *src, tagYMMVALTYPE *value);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

// The small getter keeps the second kind check after the per-thread gate.
static __forceinline unsigned char Kind(Tuple *t)
{
    return t->kind;
}

// @ 0x1016ad10 open 84% frame: 0x38 vs 0x34 aligned frame, next cursor spilled and use target check kept inline
void __fastcall GrgAvoidFpConstantLoads(tagFUNC *fn)
{
    Tuple *end = fn->blocks->last->end;
    Tuple *next;
    for (Tuple *t = fn->blocks->first->first->next; t != end; t = next) {
        next = t->next;
        Tuple *use = 0;
        __declspec(align(8)) tagYMMVALTYPE value;
        if (t->opcode != 0x159 || !MscIsFloatOrVectorConstant(t->src, &value))
            continue;

        Tuple *target;
        if (Kind(t->dst) == KIND_REG) {
            PerThread *tls = &tls_0.state;
            if (!tls->field_dd28 || !((1u << (Kind(t->dst) & 31)) & 6) || !t->dst->sym->definition)
                continue;
            use = Tuple::FindUse(t, &target);
            if (!use || use->opcode != 0x159 || Kind(use->dst) == KIND_REG)
                continue;
        }
        Tuple *constant = Tuple::MakeIntConst(g_103e7938, value.words[0]);
        if (use)
            target = use;
        else
            target = t;
        Tuple *move = Tuple::MakeUnary(0x13b, g_103e7938, target->dst, constant,
                                       Tuple::InsertBefore, target);
        if (Kind(move->dst) == 2)
            move->dst->sym = SymMakeEquiv(move->dst->sym, g_103e7938, 0, 0);
        move->dst->type = g_103e7938;
        move->line = target->line;
        Tuple::Remove(t, 0);
        if (use)
            Tuple::Remove(use, 0);
        next = move->next;
    }
}
