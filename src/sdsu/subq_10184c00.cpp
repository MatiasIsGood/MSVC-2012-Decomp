// @ 0x10184c00 open 85% other: hot path follows the 2005 source (sdsu.c), but the profile moved blocks to the cold piece, the not-safe branch is laid out inline here, and the loop locals spill differently
// `leaf` reads the single-def temp of tuple def: delete the def when its value is unused.
// The 2005 source (sdsu.c, SduRemoveNoEffectDef) gives the logic; this is the 2012 shape.
#include "tuple.h"

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char flags;
    tagSYM *home;
    int field_10[2];
    Tuple *def;
    int field_1c;
    unsigned long regNumber;
    unsigned long field_24;
};
extern TupleType g_103f336c;
int SduCheckSafeToRemove(Tuple *t, Tuple *skip);
Tuple *__fastcall SduRemoveNoEffect(Tuple *t, int force);
int remove_tmpreg(Tuple *instr, Tuple *leaf);

// The mask in a local, returned by value, keeps the full-width `and` of the original
// (docs/codegen.md; the same helper as tree_queries.cpp).
static __forceinline int kindMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

Tuple *__fastcall SduRemoveNoEffectDef(Tuple *leaf)
{
    Tuple *def = leaf->sym->def;
    Tuple *dl = Tuple::FindDstSym(def, leaf->sym);
    Tuple *d;
    Tuple *nx;
    Tuple *se;
    Tuple *user;
    Tuple *ul;
    Tuple *r;
    Tuple *tv;
    unsigned op;
    unsigned char kind;

    if (!SduCheckSafeToRemove(def, dl)) {
        op = def->opcode;
        if (op == 0 || op >= 0x4f5 || def->kind != 0xc
            || (kindMask(dl->kind) && dl->sym->def && Tuple::FindReg(def->src, dl->reg))) {
            if (def->kind == 0xe || def->kind == 0x12) {
                remove_tmpreg(def, dl);
                return def;
            }
            tv = Tuple::MakeTmpVar(dl->type);
            if (remove_tmpreg(def, dl))
                Tuple::AppendDst(def, tv);
            return def;
        }
        kind = dl->kind;
        if (kind == 1 && dl->reg && dl->reg->kind == 1) {
            dl->sym = dl->reg;
            return def;
        }
        se = Tuple::MakeExcept(0x577, g_103f336c);
        Tuple::AppendSrc(se, dl);
        Tuple::InsertAfter(def, se);
        return def;
    }
    for (d = def->dst; d; d = nx) {
        nx = d->next;
        if (d == dl)
            continue;
        if (d->kind == 1 && d->sym->kind == 1)
            continue;
        if (d->sym->def == 0)
            continue;
        user = Tuple::FindUseSym(def, d->sym, &ul);
        if (user->opcode == 0x577) {
            Tuple::RemoveDst(def, d);
            Tuple::Remove(user, 0);
        } else {
            r = Tuple::FindReg(def->src, d->reg);
            Tuple::ReplaceSrc(user, ul, r);
            Tuple::RemoveDst(def, d);
            Tuple::ReplaceSrc(def, r, Tuple::MakeTmpVar(r->type));
        }
    }
    return SduRemoveNoEffect(def, 0);
}
