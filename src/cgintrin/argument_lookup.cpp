#include "tuple.h"
struct tagSYM {
    char field_0[8];
    unsigned char storage;
    char field_9[15];
    Tuple *definition;
    char field_1c[20];
    unsigned char alignment;
};
int ItfPartialInterfSymLeaf(tagSYM *, Tuple *);
Tuple *LoDoAlignedLoad(Tuple *, Tuple *, unsigned);

// The mask in a local, returned by value, keeps the full-width `and` of this original (docs/codegen.md); the two
// kind tests of its cold loop are `test`s, as the expressions give.
static __forceinline int constArgKindMask(Tuple *t)
{
    int mask = (1u << t->kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10150d30 open 98% layout: with counts entry=1000 bi@13.0=0:0:0 bi@33.0=0:0:0 bi@45.0=0:0:0 fill and speed off it is layout (the loops stay top-tested as in the profiled original), but no order proves it: c2 puts the second loop's blocks into two or three dead-code pieces where the original has one cold piece, and keeps a lone jmp to the return; the plain build rotates the loops and keeps 0x510 in edi. The second `return 0` is needed: written as one `if (kind == KIND_REG) { ... }` c2 saves ebx and edi before the kind test
Tuple *CgiGetConstArg(Tuple *instr, Tuple *arg)
{
    if (constArgKindMask(arg))
        return arg;
    if (arg->kind != KIND_REG)
        return 0;
    tagSYM *sym = arg->sym;
    while ((instr = instr->prev) != 0) {
        if (instr->kind == KIND_BLOCK)
            return 0;
        if (!(instr->flags & TUPLE_IS_INSTR))
            continue;
        if (Tuple::FindDstSym(instr, sym))
            break;
        for (Tuple *dst = instr->dst; dst; dst = dst->next)
            if (ItfPartialInterfSymLeaf(sym, dst))
                return 0;
    }
    while (instr->opcode == 0x510) {
        Tuple *src = instr->src;
        if ((1u << src->kind) & 0x180)
            return src;
        if (!((1u << src->kind) & 6))
            break;
        instr = src->sym->definition;
        if (!instr)
            return 0;
    }
    return 0;
}

// @ 0x1014ff00 forced 0,1,4,9,2,3,6,7,5/8; frame align pad; order 4 5 < 4; speed off
Tuple *CgiEnsureAlignedArg(Tuple *instr, Tuple *arg)
{
    unsigned char alignment;
    if (arg->kind == 2 || (arg->kind == KIND_REG && arg->reg && arg->reg->storage == 2)) {
        alignment = arg->sym->alignment;
        if (!alignment)
            return arg;
    } else if (arg->kind == 6) {
        alignment = (unsigned char)arg->field_3c;
    } else {
        return arg;
    }
    unsigned bytes = (unsigned)(1ui64 << (unsigned char)(alignment - 1));
    if (bytes < (*(unsigned short *)&arg->type & 0xfffu))
        arg = LoDoAlignedLoad(instr, arg, bytes);
    return arg;
}
