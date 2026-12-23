// Tuple::AppendSrc: append an operand to a tuple's source list (tuple.obj).
#include "tuple.h"

// Keep the mask full-width (see operand_lists.cpp).
static __forceinline unsigned LeafKindMask(const Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

// Declared with its public name: the helper is a Tuple static that tuple.h does not carry.
#pragma warning(disable : 4483)
extern "C" void __fastcall __identifier(
    "?AppendSrcMemRefRegs@Tuple@@SIXPAV1@0@Z")(
    Tuple *, Tuple *);

// @ 0x100bebc0 open 54% regalloc: the list walk that finds the insert point is not reconstructed; the original links b after the last register leaf and relinks the rest
Tuple *Tuple::AppendSrc(Tuple *t, Tuple *b)
{
    if (LeafKindMask(b))
        b = UseLeaf(b);
    Tuple *p = t->src;
    if (LeafKindMask(b)) {
        if ((b->operandFlags & 0x80) || b->kind == 0xb || b->kind == 0xa) {
            if (t->kind == 0xe) {
                if (!(b->operandFlags & 0x8000))
                    __identifier("?AppendSrcMemRefRegs@Tuple@@SIXPAV1@0@Z")(t, b);
                return b;
            }
            while (p && LeafKindMask(p) && !(p->operandFlags & 0x80)
                   && p->kind != 0xb && p->kind != 0xa)
                p = p->next;
            if (p) {
                Tuple *next = p->next;
                p->next = b;
                if ((1u << b->kind) & 0x60) {
                    Tuple *tail = b;
                    while (tail->next)
                        tail = tail->next;
                    tail->next = next;
                }
                return b;
            }
        }
    }
    if (!p) {
        t->src = b;
        return b;
    }
    Tuple *tail = p;
    while (tail->next)
        tail = tail->next;
    tail->next = b;
    return b;
}
