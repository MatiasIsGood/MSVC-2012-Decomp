// except.obj: scan a filter from its start label to OPFILTEREND, registering the
// variables its instructions define.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;     // 0x08
};

void __fastcall SehSymAddFilterDef(tagSYM *s);

enum { TK_SYM = 2, TK_DATAADDR = 3, TK_INDIR = 6 };

// @ 0x101a2260 open 90%
void __fastcall SehLookAssignsInFilter(Tuple *t)
{
    for (; t->opcode != 0x575; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && t->opcode != 0x573) {
            for (Tuple *l = t->dst; l; l = l->next) {
                tagSYM *s;
                switch (l->kind) {
                case TK_SYM:
                    s = l->sym;
                    break;
                case TK_INDIR:
                    s = l->indirectSym;
                    break;
                default:
                    continue;
                }
                if (s && s->kind != 3)
                    SehSymAddFilterDef(s);
            }
            if ((t->opcode == 0x50d || t->opcode == 0x524) && t->src->kind == TK_DATAADDR) {
                Tuple *l2 = t->src;
                tagSYM *s2 = l2->sym;
                if (s2 && s2->kind != 3)
                    SehSymAddFilterDef(s2);
            }
        }
    }
}
