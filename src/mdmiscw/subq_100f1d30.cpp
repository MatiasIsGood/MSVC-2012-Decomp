// WvmGetQuestionOpDef: for a temp with two defs ("a = c ? x : y" lowered as branch + two stores),
// return the second def and (in *out) the tuple after which to leave a stub; 0 when the shape does not fit.
#include "tuple.h"
#include "sym.h"

// @ 0x100f1d30 open 97% layout: the profile-split block order and the br/lab register assignment differ; instructions, calls and rewrite sequence match
Tuple *__fastcall WvmGetQuestionOpDef(tagSYM *s, Tuple *def, Tuple **out)
{
    Tuple *t = def->next;
    Tuple *br = 0;
    Tuple *lab = 0;
    Tuple *p;

    if (t == 0)
        return 0;
    for (; t != 0; t = t->next) {
        

        if (t->kind == 0x11) {
            if (br != 0)
                return 0;
            br = t;
        } else if (t->kind == 0x1a) {
            if (lab != 0)
                return 0;
            lab = t;
        } else {
            if (t->kind == 0xf || t->opcode == 0x54b || t->opcode == 0x551 || t->opcode == 0x581 || t->opcode == 0x57a || t->opcode == 0x5d4)
                return 0;
            if (t->opcode == 0x5c8 && t->src->sym->field_c == s)
                return 0;
            if (t->opcode == 0x5ce && t->src->sym->field_c == s)
                break;
        }
    }
    if (br == 0 || br->src->kind != 4)
        return 0;
    if (br->opcode == 0x627) {
        if (lab == 0)
            return 0;
    } else if (br->opcode == 0x63f) {
        if (lab == 0)
            return 0;
    } else if (lab != 0) {
        return 0;
    }
    p = t->next;
    for (;;) {
        if (p == 0)
            return 0;
        unsigned o = p->opcode;

        if (p->kind == 0x11 || p->kind == 0xf || o == 0x54b || o == 0x551 || o == 0x581 || o == 0x57a ||
            o == 0x5d4)
            return 0;
        if (p->kind == 0x1a)
            break;
        p = p->next;
    }
    if (p->indirectSym != br->src->sym)
        return 0;
    if (lab == 0) {
        *out = br;
        return t;
    }
    p = def->prev;
    if (p != 0) {
        while (p->kind != 0x11) {
            unsigned o = p->opcode;

            if (p->kind == 0x1a || p->kind == 0xf || o == 0x54b || o == 0x551 || o == 0x581 || o == 0x57a ||
                o == 0x5d4)
                return 0;
            p = p->prev;
            if (p == 0)
                return 0;
        }
        if (p->src->kind == 4 && p->src->sym->kind == 3 && p->src->sym->label.target == lab &&
            lab->src->next == 0) {
            *out = 0;
            return t;
        }
    }
    return 0;
}
