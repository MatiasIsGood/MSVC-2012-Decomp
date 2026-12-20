#include "search_types.h"
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// @ 0x101a21f0 forced 0,1,2,4,5,14,13,6,7,8,9,11,12,15,16,10,3
unsigned long Tuple::FindPrevLineOffset(Tuple *instr)
{
    unsigned short line = instr->line;
    if (line) {
        Tuple *p = FindPrevLabelOrInstr(instr);
        if (p && p->opcode == 0x578)
            p = FindPrevLabelOrInstr(p);
        if (p) {
            if (p->kind == 0x1a) {
                p = p->prev;
                while (p && !(p->flags & 1)) {
                    if (p->line && p->line != line)
                        break;
                    p = p->prev;
                }
                if (p && !(p->flags & 1))
                    return p->line;
            } else if (p->flags & 1) {
                return p->line;
            }
        }
    }
    return line;
}

// @ 0x10146cd0 open 92% frame: byte-exact with diagnostic frame align on and layout 0,1,4,5,2,3; the original aligns esp down to eight bytes
Tuple *Tuple::ChangeLeafType(Tuple *leaf, TupleType type)
{
    switch (leaf->kind) {
    case 1:
    case 2:
        leaf->sym = SymMakeEquiv(leaf->sym, type, 0, 0);
        break;
    case 7:
        leaf->value = FixIval(leaf->value, type);
        break;
    }
    leaf->type = type;
    return leaf;
}
