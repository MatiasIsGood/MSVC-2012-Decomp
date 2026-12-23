// @ 0x100bfc70 open 44% other: reconstructed from the listing only; the auxiliary-tail walk, the t->kind==0xe path and the opcode-specific gc-ref updates are simplified, and the profile moved 94 bytes to the cold area
#include "tuple.h"

struct tagSYM {
    char field_0[0xa];
    unsigned char field_a;
};

static __forceinline int kindMask(unsigned char kind)
{
    int mask = (1 << kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsAuxiliary(Tuple *t)
{
    return !kindMask(t->kind) || (t->operandFlags & 0x80) || t->kind == 0xa || t->kind == 0xb;
}

Tuple *__fastcall Tuple::AppendDst(Tuple *t, Tuple *dst)
{    Tuple *leaf = UseLeaf(dst);
    Tuple *last = 0;
    Tuple *next;
    for (Tuple *p = t->dst; p; p = p->next) {
        if (IsAuxiliary(p))
            break;
        last = p;
    }
    if (last)
        last->next = leaf;
    else
        t->dst = leaf;
    if ((1 << leaf->kind) & 0x60) {
        // memref registers follow in the original (AppendSrcMemRefRegs)
    }
    switch (t->opcode) {
    case 0x32:
    case 0x53d:
        if (((1u << t->src->kind) & 6) && (t->src->sym->field_a & 0x40))
            t->set_isGcPtrRef(1);
        break;
    case 0x510:
    case 0x512:
        if (((1u << t->src->kind) & 6) && (t->src->sym->field_a & 0x40))
            t->set_isGcPtrRef(1);
        if (t->src->flags & 0x80)
            t->set_isGcPtrRef(1);
        // fall through
    case 0x545:
    case 0x553:
        if ((1u << t->dst->kind) & 6) {
            if (t->flags & 0x80)
                t->dst->sym->field_a |= 0x40;
            if (t->dst->sym->field_a & 0x40)
                t->set_isGcPtrRef(1);
        }
        break;
    }
    return leaf;
}
