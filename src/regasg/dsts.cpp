// Assigning registers to the destinations of tuples.
#include "regasg.h"

struct tagBV;
struct tagSBVNEXTPOS { void *node; unsigned bits[2]; };
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *__fastcall RegFindAssignedReg(tagSYM *);
tagSYM *__fastcall RegAssign(Tuple *, Tuple *);
tagSYM *__fastcall RegGetSubReg(tagSYM *, int, int);
void __fastcall RegFixConflict(Tuple *, unsigned long);

// @ 0x101e2dd0 open 90% regalloc: sparse bit index in eax and early destination test
void __fastcall RegAssignDsts(Tuple *t)
{
    for (Tuple *u = t->dst; u; u = u->next) {
        if (u->kind == KIND_REG) {
            tagSYM *sym = u->reg;
            if (sym->field_8 == 1) {
                tagSYM *cls = (tagSYM *)sym->field_c;
                unsigned long reg = cls->field_20;
                if (reg < 0x160) {
                    tagSYM *held = tls_0.regmap[reg];
                    if (held && held->field_8 == 3 && held->field_18)
                        RegFixConflict(t, reg);
                    if (u->sym->field_8 != 1)
                        tls_0.regmap[reg] = cls;
                }
            } else {
                tagSYM *assigned = RegFindAssignedReg(sym);
                if (assigned == (tagSYM *)tls_0.temp)
                    assigned = RegAssign(u, t);
                int size = (unsigned short)u->type.bits & 0xfff;
                u->reg = RegGetSubReg(assigned, size * 8, u->sym->field_28 * 8);
            }
        } else if (u->kind == 0xa) {
            tagSBVNEXTPOS pos;
            tagBV *bv = (tagBV *)u->field_24;
            for (unsigned long reg = SbvNextEx(bv, &pos); reg != -1UL; reg = SbvNextEx(0, &pos)) {
                if (reg < 0x160) {
                    tagSYM *held = tls_0.regmap[reg];
                    if (held && held->field_8 != 1)
                        RegFixConflict(t, reg);
                }
            }
        }
    }
}
