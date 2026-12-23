// @ 0x100f1d30 open 97% layout: instruction stream is right (ported from the 2005 source, opcodes renumbered); the remaining difference is block order/loop rotation (the profile keeps the br/lab assignment blocks and the second scan's loop-back out of line) and small register choices (the original loads p->src->kind into al before cmp al,4).
#include "tuple.h"

#pragma pack(push, 1)
struct tagSYM {
    unsigned field_0;          // 0x00
    void *symbol;              // 0x04
    unsigned char kind;        // 0x08
    char pad_9[3];
    tagSYM *base;              // 0x0c
    char field_10[0x24];
    unsigned char field_34;    // 0x34
    char field_35[2];
    Tuple *field_37;           // 0x37
};
#pragma pack(pop)

enum { KIND_RETURN = 0xf, KIND_BRANCH = 0x11, TK_CODEADDR = 4 };

// For a temp with two defs ("a = c ? x : y" lowered as branch + two stores), returns the second def
// and, in *out, the tuple after which to leave a stub; 0 when the shape does not fit.
Tuple *__fastcall WvmGetQuestionOpDef(tagSYM *s, Tuple *def, Tuple **out)
{
    Tuple *t = def->next;
    Tuple *br = 0;
    Tuple *lab = 0;
    Tuple *p;

    if (t == 0)
        return 0;
    for (; t != 0; t = t->next) {
        if (t->kind == KIND_BRANCH) {
            if (br != 0)
                return 0;
            br = t;
        } else if (t->kind == KIND_LABEL) {
            if (lab != 0)
                return 0;
            lab = t;
        } else {
            unsigned o = t->opcode;
            if (t->kind == KIND_RETURN || o == 0x54b || o == 0x551 || o == 0x581 || o == 0x57a || o == 0x5d4)
                return 0;
            if (o == 0x5c8 && t->src->sym->base == s)
                return 0;
            if (o == 0x5ce && t->src->sym->base == s)
                break;
        }
    }
    if (br == 0 || br->src->kind != TK_CODEADDR)
        return 0;
    if (br->opcode == 0x627 || br->opcode == 0x63f) {
        if (lab == 0)
            return 0;
    } else if (lab != 0) {
        return 0;
    }
    p = t->next;
    if (p == 0)
        return 0;
    for (;;) {
        unsigned o = p->opcode;

        if (p->kind == KIND_BRANCH || p->kind == KIND_RETURN ||
            o == 0x54b || o == 0x551 || o == 0x581 || o == 0x57a || o == 0x5d4)
            return 0;
        if (p->kind == KIND_LABEL)
            break;
        p = p->next;
        if (p == 0)
            return 0;
    }
    if (p->field_2c != (int)br->src->sym)
        return 0;
    if (lab == 0) {
        *out = br;
        return t;
    }
    p = def->prev;
    if (p != 0) {
        while (p->kind != KIND_BRANCH) {
            unsigned o = p->opcode;

            if (p->kind == KIND_LABEL || p->kind == KIND_RETURN ||
                o == 0x54b || o == 0x551 || o == 0x581 || o == 0x57a || o == 0x5d4)
                return 0;
            p = p->prev;
            if (p == 0)
                return 0;
        }
        unsigned char k = p->src->kind;
        if (k == TK_CODEADDR && p->src->sym->field_34 == 3 &&
            p->src->sym->field_37 == lab && lab->src->next == 0) {
            *out = 0;
            return t;
        }
    }
    return 0;
}




