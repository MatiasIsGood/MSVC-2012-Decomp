// @ 0x1008cdc0 open 79%
// sdsu.obj: SduReplicatePureTree - copy the tree feeding temp `s` and, recursively,
// the trees feeding it; each copied tree's destination gets a fresh single-def temp.
// *first/*last span the copy; returns a leaf for the root's value. The 2005 compiler
// has the same function (SduReplicatePureTree in sdsu.c), used as the guide here.
#include "tuple.h"
#include "sym.h"

tagSYM *__fastcall SymMakeTmpReg(TupleType type);   // ?SymMakeTmpReg@@YIPAUtagSYM@@VTupleType@@@Z
Tuple *__fastcall SduReplicatePureTree(tagSYM *s, Tuple **first, Tuple **last);

Tuple *__fastcall SduReplicatePureTree(tagSYM *s, Tuple **first, Tuple **last)
{
    Tuple *c = Tuple::Copy(s->sdsu.definition, 0);
    Tuple *l = c->src;
    *first = c;
    *last = c;

    while (l != 0) {
        Tuple *nx = l->next;
        // IS_TREE: a register operand, with a definition behind its symbol
        if (((1 << l->kind) & 6) != 0 && l->sym->sdsu.definition != 0) {
            Tuple *f2;
            Tuple *l2;
            Tuple *r = SduReplicatePureTree(l->sym, &f2, &l2);
            if (l->type.bits != r->type.bits) {
                r->type = l->type;
                r->sym = SymMakeEquiv(r->sym, 0, r->type, 0, 0);
            }
            Tuple::ReplaceAndUnlinkSrc(*last, l, r);
            Tuple::Free(l);
            Tuple::InsertListAfter(l2, *first, 0);
            *first = f2;
        }
        l = nx;
    }

    Tuple *rr = 0;
    for (l = (*last)->dst; l != 0; l = l->next) {
        if (((1 << l->kind) & 6) != 0 && l->sym->sdsu.definition != 0) {
            tagSYM *old = l->sym;
            tagSYM *n = SymMakeTmpReg(l->type);
            l->sym = n;
            l->reg = n;
            n->sdsu.definition = *last;
            if (old->field_c == s->field_c) {
                rr = Tuple::Copy(l, 0);
                if (rr->type.bits != s->field_0.bits) {
                    rr->type = s->field_0;
                    rr->sym = SymMakeEquiv(rr->sym, 0, rr->type, 0, 0);
                }
            }
        }
    }
    return rr;
}
