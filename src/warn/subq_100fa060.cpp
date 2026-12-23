// C4700 false positive: a use that is an and/or/xor feeding straight back into
// the same variable (x &= x style), directly or through single-def temps.
#include "tuple.h"
#include "sym.h"

Tuple *__fastcall FindUse(Tuple *t, tagSYM *sym, Tuple **out);
int __fastcall WrnIsMMIntrinApparentlyLegalUseBeforeDef(Tuple *t, Tuple *leaf);

// The two words at 0x24/0x28 are read as an integer offset and size here.
static __forceinline int SymOffset(tagSYM *s) { return (int)(long)s->field_24; }
static __forceinline int SymSize(tagSYM *s) { return (int)s->field_28; }

// @ 0x100fa060 open 95% regalloc: leaf/t/cur have different register homes (original: leaf ebx, t [ebp-8], cur in eax) and the profile block order differs
int __fastcall ApparentlyLegalUseBeforeDef(Tuple *t, Tuple *leaf)
{
    Tuple *scratch;

    if (leaf->operandFlags & 0x80)
        return 0;

    tagSYM *ls = leaf->sym;
    int found = t->opcode == 0x531 || t->opcode == 0x532 || t->opcode == 0x533;
    Tuple *cur = t;
    while (cur->dst && ((1 << cur->dst->kind) & 6) && cur->dst->sym->sdsu.definition) {
        cur = FindUse(cur, cur->dst->sym, &scratch);
        if (cur->opcode == 0x531 || cur->opcode == 0x532 || cur->opcode == 0x533)
            found = 1;
    }
    if (found && cur->dst && cur->dst->kind == 2) {
        tagSYM *d = cur->dst->sym;
        if (d->field_c == ls->field_c &&
            (d == ls || (SymOffset(d) < SymOffset(ls) + SymSize(ls) &&
                         SymOffset(ls) < SymOffset(d) + SymSize(d))))
            return 1;
    }
    return WrnIsMMIntrinApparentlyLegalUseBeforeDef(t, leaf) != 0;
}
