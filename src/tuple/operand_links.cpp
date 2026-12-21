#include "operand_lists.h"

// The x86 shift uses the low five bits, including for non-leaf kinds.
static __forceinline unsigned isLeafKind(unsigned kind)
{
    return (1u << (kind & 31)) & 0xffe;
}

// @ 0x1004cd20 open 86% regalloc: separate kind shifts but the seed stays in eax instead of esi and both masks use test
Tuple *Tuple::InsertAfterLeaf(Tuple *instr, Tuple *after, Tuple *leaf)
{
    Tuple *p = UseLeaf(leaf);
    p->next = after->next;
    after->next = p;
    if (isLeafKind(p->kind) && p->IsMemRef() && !(p->operandFlags & 0x8000))
        AppendSrcMemRefRegs(instr, p);
    return p;
}

// The mask in a local, returned by value, keeps the full-width `and` of the original (as in src/tuple/cmpinstrs.cpp);
// the single `return` of Tuple::IsLeaf and Tuple::IsMemRef lets the compiler narrow the tests to `test`.
static __forceinline int leafKindMask(unsigned kind)
{
    int mask = (1 << kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int memRefKindMask(unsigned kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10141b20 forced 0,1,2,5,6,4,7,8,9,12,3/10,11
Tuple *Tuple::AppendMemRefReg(Tuple *instr, Tuple *reg)
{
    if (leafKindMask(reg->kind))
        reg = UseLeaf(reg);
    Tuple *p = instr->src;
    if (!p) {
        instr->src = reg;
    } else {
        Tuple *last = 0;
        while (p != reg) {
            last = p;
            p = p->next;
            if (!p) {
                if (last)
                    last->next = reg;
                break;
            }
        }
    }
    if (memRefKindMask(reg->kind) && !(reg->operandFlags & 0x8000))
        AppendSrcMemRefRegs(instr, reg);
    return reg;
}

// @ 0x100b8ab0 open 93% schedule: one kind shift serves both masks (shl edx, cl; mov eax, edx) where the original shifts twice (mov eax, edx; shl eax, cl, then shl edx, cl after the flags store); no cse or recalc line separates them, and the blocks are in another order
Tuple *Tuple::UnlinkDst(Tuple *instr, Tuple *dst)
{
    Tuple *prev = 0;
    for (Tuple *p = instr->dst; p && p != dst; p = p->next)
        prev = p;
    if (prev)
        prev->next = dst->next;
    else
        instr->dst = dst->next;
    dst->next = 0;
    if (leafKindMask(dst->kind)) {
        dst->operandFlags &= ~0x40;
        if (dst->IsMemRef())
            UnlinkMemRefRegs(instr, dst);
    }
    return dst;
}

// @ 0x101b1e80 forced 0,1,2,3,5,6,7,12,4/8,9,10,11
void Tuple::RemoveMemRefRegs(Tuple *instr, Tuple *mem)
{
    Tuple *base = mem->src;
    if (base) {
        if (base->kind != 7)
            base->operandFlags &= ~0x80;
        if (mem->operandFlags & 0x8000)
            Free(base);
        else
            RemoveSrc(instr, base);
        mem->src = 0;
    }
    Tuple *index = mem->dst;
    if (index) {
        index->operandFlags &= ~0x80;
        if (mem->operandFlags & 0x8000)
            Free(index);
        else
            RemoveSrc(instr, index);
        mem->dst = 0;
    }
}
