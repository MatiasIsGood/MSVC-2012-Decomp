// SehLookAssignsInFilter: scan a filter from its start label to OPFILTEREND, registering the
// variables its instructions define (except.obj).
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;                             // 0x08
};

void SehSymAddFilterDef(tagSYM *);

// @ 0x101a2260 open 90% layout: c2 rotates the outer loop and hoists 0x575 into ebx (original keeps the test at the top with an immediate compare)
void __fastcall SehLookAssignsInFilter(Tuple *t)
{
    Tuple *l;
    tagSYM *s;

    for (;;) {
        if (t->opcode == 0x575)
            break;
        if ((t->flags & TUPLE_IS_INSTR) && t->opcode != 0x573) {
            for (l = t->dst; l != 0; l = l->next) {
                switch (l->kind) {
                case 2:
                    s = l->sym;
                    break;
                case 6:
                    s = l->indirectSym;
                    break;
                default:
                    continue;
                }
                if (s != 0 && s->kind != 3)
                    SehSymAddFilterDef(s);
            }
            if ((t->opcode == 0x50d || t->opcode == 0x524) && t->src->kind == 3) {
                Tuple *l2 = t->src;
                tagSYM *s2 = l2->sym;
                if (s2 != 0 && s2->kind != 3)
                    SehSymAddFilterDef(s2);
            }
        }
        t = t->next;
    }
}
