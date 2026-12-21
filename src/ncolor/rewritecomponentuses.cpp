// Rewrite the register operands of an instruction and repair references at its position.
#include "tuple.h"
struct tagSYM {
    char pad_0[0xc];
    tagSYM *home;
    char pad_10[0x28];
    unsigned candidate;
};
struct Ref {
    Ref *next;
    Tuple *where;
    char pad_8[0xc];
    unsigned position;
    int field_18;
    unsigned flags;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0x1c];
    Ref *uses;
    char pad_24[0x14];
    unsigned flags;
};
struct tagNCOLLIFETIME {
    char pad_0[8];
    tagNCOLREGION *regions;
    char pad_c[0x50];
};
extern __declspec(thread) tagNCOLLIFETIME *tls_f640;
extern __declspec(thread) Tuple **tls_f654;
tagSYM *NColGetPhysregAssignedAtAppear(unsigned, tagNCOLLIFETIME *);
tagSYM *NColMdGetSubreg(Tuple *, tagSYM *, tagSYM *);
Tuple *NColFindFirstComponentUse(tagSYM *, unsigned);
void NColMoveComponentDef(tagSYM *, Tuple *, Tuple *);

// @ 0x100c6830 open 91% regalloc: the second argument to NColMdGetSubreg is dead in the original. Forcing that convention alone leaves differences in the reference walk
void NColRewriteComponentUses(Tuple *t, unsigned position)
{
    for (Tuple *op = t->src; op; op = op->next) {
        if (op->kind != KIND_REG)
            continue;
        tagSYM *sym = op->sym->home;
        tagNCOLLIFETIME *life = &tls_f640[sym->candidate];
        tagSYM *reg = NColGetPhysregAssignedAtAppear(position, life);
        op->reg = NColMdGetSubreg(op, sym, reg);
        for (tagNCOLREGION *r = life->regions; r; r = r->next) {
            for (Ref *ref = r->uses; ref; ref = ref->next) {
                if (ref->position != position || (ref->flags & 1))
                    continue;
                if (r->flags & 4) {
                    NColMoveComponentDef(sym, NColFindFirstComponentUse(sym, position), tls_f654[position]);
                } else {
                    Tuple *q = ref->where;
                    if (q) {
                        while (q->kind != KIND_BLOCK && q != t)
                            q = q->prev;
                        if (q->kind == KIND_BLOCK)
                            continue;
                    }
                    ref->where = t;
                }
            }
        }
    }
}
