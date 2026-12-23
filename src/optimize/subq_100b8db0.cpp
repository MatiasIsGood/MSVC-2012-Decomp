// OptBuildTree: flatten a pure expression into a tree (optimize.obj). Follows the 2005 source
// (MSVC-2005-Decomp/c2/optimize.c) with the 2012 tuple layout.
#include "tuple.h"

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // 0x18
};

Tuple *__fastcall OptBuildTree(Tuple *t);
int __fastcall OptEndOfPureExpr(Tuple *t, Tuple *use);
Tuple *__fastcall OptTupMakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                                     void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
unsigned char __fastcall FPMIsTupAssociative(unsigned long opcode);

static __forceinline Tuple *DefOf(Tuple *t)
{
    return ((tagSYM *)t->sym)->def;
}

static __forceinline int IsSymRef(Tuple *t)
{
    int mask = 1 << t->kind;
    return mask & 6;
}

// partial: the 2005 body is all present, but the 2012 original is 1125 bytes against the 436 of 2005: it has
// more of the tree flattening (the Init/type rebuild, more splice cases) that this draft does not cover yet.
// @ 0x100b8db0 open 33% partial: only the 2005-sized body, the 2012 function is much larger
Tuple *__fastcall OptBuildTree(Tuple *t)
{
    Tuple *l;
    Tuple *nx;
    Tuple *c;
    Tuple *d;
    int negNext;
    int isFloat = t->type.BaseType() == 2;

    l = t->src;
    negNext = 0;
    t->src = 0;
    while (l != 0) {
        TupleType lty, cty;
        l->operandFlags &= ~0x40;
        nx = l->next;
        l->next = 0;
        c = l;
        if (IsSymRef(l)) {
            d = DefOf(l);
            if (d != 0 && (d->operandFlags & 0xff) == 2 && OptEndOfPureExpr(d, l) == 0) {
                c = OptBuildTree(d);
                if (c != l) {
                    lty = l->type;
                    if (t->opcode == 0x514)
                        cty = l->type;
                    else
                        cty = t->type;
                    if (cty.bits != c->type.bits && c->opcode != 0x53d && cty.bits != lty.bits)
                        c = OptTupMakeTmpUnary(0x514, c->type, c, 0, 0);
                    if (c != l)
                        Tuple::Free(l);
                }
            }
        }
        if (t->opcode == 0x510) {
            if (negNext != 0) {
                c = OptTupMakeTmpUnary(0x516, c->type, c, 0, 0);
                negNext = 0;
            }
        } else if (t->opcode == 0x52d && !isFloat) {
            t->opcode = 0x510;
            negNext = 1;
        }
        l = nx;
        int splice = 0;
        if (t->opcode == c->opcode) {
            if (isFloat) {
                if (FPMIsTupAssociative(t->opcode) != 0)
                    splice = 1;
            } else {
                switch (c->opcode) {
                case 0x510:
                case 0x534:
                case 0x531:
                case 0x532:
                case 0x533:
                case 0x535:
                case 0x536:
                    splice = 1;
                    break;
                }
            }
        }
        if (!splice) {
            Tuple::AppendSrc(t, c);
            continue;
        }
        // same associative operator: splice c's operands into t
        if (t->src != 0) {
            d = t->src;
            while (d->next != 0)
                d = d->next;
            d->next = c->src;
        } else {
            t->src = c->src;
        }
        c->src = 0;
        Tuple::Free(c);
    }
    return t;
}
