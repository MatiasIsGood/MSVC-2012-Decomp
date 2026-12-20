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

// @ 0x100b9780 open 71% frame: no ebp frame; the source loop shares the shifted kind mask and both loops use immediate 0x8000 instead of ebx
void Tuple::DetachInstrMemRefRegs(Tuple *instr)
{
    for (Tuple *p = instr->dst; p; p = p->next)
        if (p->IsMemRef())
            p->operandFlags |= 0x8000;
    Tuple *prev = 0, *next;
    for (Tuple *p = instr->src; p; p = next) {
        next = p->next;
        if (p->IsMemRef())
            p->operandFlags |= 0x8000;
        if (p->IsLeaf() && (p->operandFlags & 0x80)) {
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
