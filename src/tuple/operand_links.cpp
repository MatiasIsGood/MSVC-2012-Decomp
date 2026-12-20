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

// @ 0x10141b20 open 87% regalloc: instr uses edi and the shared shift seed uses ebx instead of the reverse
Tuple *Tuple::AppendMemRefReg(Tuple *instr, Tuple *reg)
{
    if (reg->IsLeaf())
        reg = UseLeaf(reg);
    Tuple *p = instr->src;
    if (!p) {
        instr->src = reg;
    } else {
        Tuple *last = 0;
        do {
            if (p == reg) {
                last = 0;
                break;
            }
            last = p;
            p = p->next;
        } while (p);
        if (last)
            last->next = reg;
    }
    if (reg->IsMemRef() && !(reg->operandFlags & 0x8000))
        AppendSrcMemRefRegs(instr, reg);
    return reg;
}

// @ 0x100b8ab0 open 86% frame: padding alone gives push ecx without the ebp frame; the masked shift count also needs an extra register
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
    if (isLeafKind(dst->kind)) {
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
