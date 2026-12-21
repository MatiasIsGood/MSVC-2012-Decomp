#include "search_types.h"

// @ 0x1019b780 forced 0,4,5,9,6,8,1,3,10,12,11,7,2
void Tuple::AttachInstrMemRefRegs(Tuple *instr)
{
    int found = 0;
    for (Tuple *p = instr->dst; p; p = p->next) {
        if (p->IsMemRef()) {
            p->operandFlags &= ~0x8000;
            found = 1;
        }
    }
    for (Tuple *p = instr->src; p; p = p->next) {
        if (p->IsMemRef()) {
            p->operandFlags &= ~0x8000;
            found = 1;
        }
    }
    if (found)
        AppendSrcInstrMemRefRegs(instr);
}

// The masks in locals, returned by value, keep the full-width `and`s of this original (docs/codegen.md); Tuple::IsMemRef
// and Tuple::IsLeaf, with their single `return`, give the `test`s of the other functions of this file.
static __forceinline int detachMemRefKindMask(unsigned kind)
{
    int mask = (1u << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int detachLeafKindMask(unsigned kind)
{
    int mask = (1u << kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100b9780 open 84% schedule: one kind shift serves both masks (xor edx, edx; inc edx; shl edx, cl; test dl, 0x60, then test edx, 0xffe) where the original shifts twice, each from its own seed (and eax, 0x60, then and eax, 0xffe); no cse line separates them; no frame, and block order and registers follow the profile
void Tuple::DetachInstrMemRefRegs(Tuple *instr)
{
    Tuple *dst = instr->dst;
    Tuple *src = instr->src;
    for (Tuple *p = dst; p; p = p->next)
        if (detachMemRefKindMask(p->kind))
            p->operandFlags |= 0x8000;
    Tuple *prev = 0, *next;
    for (Tuple *p = src; p; p = next) {
        next = p->next;
        if (detachMemRefKindMask(p->kind))
            p->operandFlags |= 0x8000;
        if (detachLeafKindMask(p->kind) && (p->operandFlags & 0x80)) {
            prev->next = next;
            p->next = 0;
        } else {
            prev = p;
        }
    }
}

// @ 0x100994b0 forced 0,1,2,3,6,7,13,8,9,12~,10,11,4,5; frame align pad
void Tuple::RemoveVolatilePASes(Tuple *instr, int sources)
{
    if (!tls_ec38)
        return;
    Tuple *next;
    if (sources) {
        for (Tuple *p = instr->src; p; p = next) {
            next = p->next;
            if (p->kind == 11 && (p->operandFlags & 0x100))
                RemoveSrc(instr, p);
        }
    } else {
        for (Tuple *p = instr->dst; p; p = next) {
            next = p->next;
            if (p->kind == 11 && (p->operandFlags & 0x100))
                RemoveDst(instr, p);
        }
    }
}
