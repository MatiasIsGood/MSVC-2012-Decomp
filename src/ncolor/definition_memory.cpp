// build: ltcg
#include "tuple.h"
struct Definition {
    Definition *next;
    unsigned position;
};
struct tagNCOLLIFETIME {
    char field_0[0x14];
    Definition *defs;
    char field_18[0x44];
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    tagSYM *root;
    char field_10[0x14];
    int size;
    int offset;
    char field_2c[0xc];
    unsigned lifetime;
};
struct ExtraReg {
    ExtraReg *next;
    int field_4;
    tagSYM *reg;
};
// In a one-file LTCG link the thread offsets are resolved here.
struct ThreadState {
    char field_0[0xf640];
    tagNCOLLIFETIME *lifetimes;
    char field_f644[0x10];
    Tuple **instructions;
    char field_f658[0x84];
    ExtraReg *extraRegs;
};
__declspec(thread) ThreadState tls_0;
tagSYM *NColGetPhysregAssignedAtAppear(unsigned, tagNCOLLIFETIME *);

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

// @ 0x100c6700 open 94% layout: 0,1,2,8,9,10,11,13,14,15,3,4,5,6,7~,17,18,12,16 leaves only the TLS reload before the loop test instead of on its back edge.
int NColAllDefsSameMem(tagNCOLLIFETIME *life, Tuple *store)
{
    Tuple *mem = store->dst;
    for (Definition *d = life->defs; d; d = d->next) {
        Tuple *t = tls_0.instructions[d->position];
        if (!MscIsTupCopy(t, 0) || t->dst->kind != KIND_REG ||
            (t->src->kind != 6 && t->src->kind != 2) || t->dst->next ||
            Tuple::CmpLeafs(t->src, mem)) {
            do {
                t = t->next;
            } while (t->opcode == 0x577);
            if (!MscIsTupCopy(t, 0) || t->src->kind != KIND_REG ||
                (t->dst->kind != 2 && t->dst->kind != 6) || Tuple::CmpLeafs(t->dst, mem))
                return 0;
        }
    }
    return 1;
}

// @ 0x100c78d0 open 88% regalloc: c2 spills the overlapping register offset into a third local and reloads the TLS base inside the list walk.
int NColRecalcUsesExtraReg(tagNCOLLIFETIME *life, unsigned pos)
{
    ExtraReg *extra = tls_0.extraRegs;
    if (!pos)
        pos = life->defs->position;
    for (Tuple *src = tls_0.instructions[pos]->src; src; src = src->next) {
        if (src->kind != KIND_REG)
            continue;
        tagSYM *reg = src->reg;
        if (!reg) {
            reg = NColGetPhysregAssignedAtAppear(pos, &tls_0.lifetimes[src->sym->lifetime]);
            if (!reg)
                continue;
        }
        if (extra && reg->kind == 1) {
            ExtraReg *p = extra;
            tagSYM *root = reg->root;
            do {
                tagSYM *other = p->reg;
                if (root == other->root &&
                    (reg == other || (reg->offset < other->size + other->offset &&
                                      other->offset < reg->size + reg->offset)))
                    return 1;
                p = p->next;
            } while (p);
        }
    }
    return 0;
}
