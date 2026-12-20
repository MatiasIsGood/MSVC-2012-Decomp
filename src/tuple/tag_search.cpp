// build: ltcg /Ob1
#include "search_types.h"

// Keep the lookup visible so the caller can retain sym in edx across the call.
Tuple *Tuple::FindDstSym(Tuple *instr, tagSYM *sym)
{
    Tuple *p;
    for (p = instr->dst; p; p = p->next) {
        if ((1u << p->kind) & 6) {
            tagSYM *s = p->sym;
            if (s->base == sym->base && (s == sym ||
                (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    }
    return p;
}

// @ 0x101899f0 forced 0,1,2,3,4,5,6,9,10,12,13,15,7,8,14,11; reg number ecx; speed off
Tuple *Tuple::ReassociateSymbolTagSearchBackward(Tuple *instr, tagSYM *sym, tagSYM *tag)
{
    if (instr->flags & 1) {
        do {
            unsigned char kind = instr->kind;
            if (kind == 0x19 || kind == 0x1a || kind == 0x11 || kind == 0xf)
                break;
            if (instr->flags & 1) {
                Tuple *dst = FindDstSym(instr, sym);
                if (dst) {
                    if (dst == instr->dst) {
                        int number = tag->number;
                        if (number > 65535)
                            number = 65535;
                        instr->symbolTag = (unsigned short)number;
                    }
                    return instr;
                }
            }
            instr = instr->prev;
        } while (instr);
    }
    return 0;
}
