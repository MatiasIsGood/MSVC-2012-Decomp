// build: ltcg
// A singleton can fold only when its definition and use lists permit replacing the register.
#include "tuple.h"
struct tagBV;
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLREGION {
    char pad_0[0x10];
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs, *uses;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    char pad_8[0x1c];
    tagBV *field_24;
    char pad_28[8];
    Tuple *mem;
    char pad_34[0x18];
    unsigned flags;
};
struct AllocatorTls {
    char pad_0[0xf654];
    Tuple **instructions;
};
__declspec(thread) AllocatorTls tls_0;

int NColSourceOfLoadCanBeFolded(tagNCOLREGION *, tagNCOLLIFETIME *);
int NColCanReplaceWithMem(tagNCOLREGION *, tagSYM *, tagBV *, Tuple *);

// As in peeps/storedst.cpp, the link sees that MscIsTupCopy ignores its second argument.
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && (type.bits & 0xfff) <= 16;
}

__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!CopyOperandType(t->src->type) || !CopyOperandType(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return (t->type.bits & 0xfff) < 16;
    default:
        return 0;
    }
}

static __forceinline bool singleLoad(Tuple *t)
{
    return MscIsTupCopy(t, 0) && t->dst->kind == KIND_REG &&
           (t->src->kind == 2 || t->src->kind == 6) && !t->dst->next;
}

// @ 0x100cabf0 open 91% regalloc: the original keeps the lifetime in edi and region in esi. This build uses ebx and edi, and keeps the single-load test in the hot path.
int NColIsFoldableSingleton(tagNCOLREGION *region, tagNCOLLIFETIME *life)
{
    if (!NColSourceOfLoadCanBeFolded(region, life)) {
        if (region->ranges->start == region->ranges->end &&
            NColCanReplaceWithMem(region, life->sym, life->field_24, life->mem))
            return 1;
        return 0;
    }
    tagNCOLTUPNUMLIST *def = region->defs;
    if (def && def->next)
        return 0;
    if ((life->flags & 0x80) && def) {
        Tuple *t = tls_0.instructions[def->position];
        if (region->uses && !region->uses->next && !singleLoad(t) &&
            t != tls_0.instructions[region->uses->position])
            return 0;
    }
    tagNCOLTUPNUMLIST *use = region->uses;
    if (use && use->next && region->ranges->start != region->ranges->end) {
        use = use->next;
        if (use->next)
            return 0;
        Tuple *t = tls_0.instructions[use->position];
        if (!MscIsTupCopy(t, 0) || t->src->kind != KIND_REG ||
            (t->dst->kind != 2 && t->dst->kind != 6) || Tuple::CmpLeafs(t->dst, life->mem))
            return 0;
    }
    return 1;
}
