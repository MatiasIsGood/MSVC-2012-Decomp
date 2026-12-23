// WpaBUEnterTupList (wpabu.obj): walk a tuple list and update the single def/use record of every
// temporary symbol it defines or uses; the asm-like tuples are handled by their own helpers.
#include "tuple.h"

enum WPA_PHASE { WPAP_BEGIN };

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                     // 0x08
    char pad_9[3];
    struct SymBase {
        char pad_0[4];
        void *ssr;                          // 0x04
    } *base;                                // 0x0c
};

void __fastcall WpaBUAddDef(tagSYM *sym, Tuple *def);
void __fastcall WpaBUAddUse(tagSYM *sym, Tuple *use);
Tuple *__fastcall EhFuncletTuples(Tuple *t);
void __fastcall WpaBUMakeAsmConserv(Tuple *t, WPA_PHASE phase);
void __fastcall WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE phase);

// @ 0x10099770 open 90% regalloc: the body is complete; the profile splits the asm-opcode path into the cold piece (ours stays inline), the loop-entry jump and `lea ecx,[ecx]` pad differ, and before WpaSetSymNoRestrict ours reloads edx with the phase while the original still has it there
void __fastcall WpaBUEnterTupList(Tuple *t, WPA_PHASE phase)
{
    for (; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        switch (t->opcode) {
        case 0x555:
            for (Tuple *l = t->dst; l; l = l->next) {
                if (l->kind == 2 && l->sym) {
                    tagSYM *s = l->sym;
                    if (s->base->ssr)
                        WpaSetSymNoRestrict(s, phase);
                }
            }
            WpaBUMakeAsmConserv((Tuple *)t->field_3c, phase);
            break;
        case 0x579:
            WpaBUEnterTupList(EhFuncletTuples(t), phase);
            break;
        default:
            for (Tuple *l = t->dst; l; l = l->next) {
                if (l->kind == 2) {
                    tagSYM *s = l->sym;
                    if (s->kind == 3)
                        WpaBUAddDef(s, t);
                }
            }
            for (Tuple *l = t->src; l; l = l->next) {
                if (l->kind == 2) {
                    tagSYM *s = l->sym;
                    if (s->kind == 3)
                        WpaBUAddUse(s, t);
                }
            }
            break;
        }
    }
}
