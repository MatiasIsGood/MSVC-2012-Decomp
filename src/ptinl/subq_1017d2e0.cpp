// ptinl.obj: PtInlGetInstrEffect - marks the bit-vector bits an instruction reads (use) and writes (def).
#include "fleet/tuple_s032.h"

struct tagBV;

struct tagSYM {
    char field_0[0x10];
    tagSYM *equivNext;   // 0x10
    char field_14[0xc];
    unsigned key;        // 0x20
    int field_24;        // 0x24
    int offset;          // 0x28
};

unsigned __fastcall SbvNextEx(tagBV *, void *);          // next set bit, -1 at the end
void __fastcall SbvSetBit(tagBV *, unsigned);            // set one bit
tagSYM *__fastcall SymKeyToSym(unsigned);                // key -> symbol
tagSYM *__fastcall SSGetBESym(void *);

// @ 0x1017d2e0 open 75% frame: the original reserves 0x28 bytes of locals (0x10 more than ours) and keeps t in
// ebx with the first SBV walk over t->dst split from the t->src one; the 0x599 list loop is in the cold area.
// Our tuple is in edi and the dst/src walks are merged.
void __fastcall PtInlGetInstrEffect(Tuple *t, tagBV *use, tagBV *def)
{
    if (!(t->flags & 1)) {
        if (t->opcode == 0x599) {
            for (Tuple *n = (Tuple *)t->field_28; n; n = n->next) {
                for (tagSYM *m = SSGetBESym(n->src); m; m = m->equivNext)
                    SbvSetBit(use, m->key);
            }
        }
        return;
    }
    char it[0x18];
    if (!t->dst) {
        for (Tuple *l = t->src; l; l = l->next) {
            if (l->kind == 2) {
                tagSYM *s = (tagSYM *)l->field_24;
                for (tagSYM *m = s->equivNext; m; m = m->equivNext)
                    if (m == s || (m->offset < s->offset + s->field_24
                                   && s->offset < m->offset + m->field_24))
                        SbvSetBit(use, m->key);
            } else if (l->kind > 4) {
                for (unsigned k = SbvNextEx((tagBV *)t->field_2c, it); k != (unsigned)-1;
                     k = SbvNextEx((tagBV *)t->field_2c, it)) {
                    tagSYM *m = SymKeyToSym(k);
                    for (; m; m = m->equivNext)
                        SbvSetBit(use, m->key);
                }
                SbvSetBit(use, -2);
            }
        }
    }
    for (Tuple *l = t->dst; l; l = l->next) {
        if (l->kind == 2) {
            tagSYM *s = (tagSYM *)l->field_24;
            for (tagSYM *m = s->equivNext; m; m = m->equivNext)
                if (m == s || (m->offset < s->offset + s->field_24
                               && s->offset < m->offset + m->field_24))
                    SbvSetBit(def, m->key);
        } else if (l->kind > 4) {
            for (unsigned k = SbvNextEx((tagBV *)t->field_24, it); k != (unsigned)-1;
                 k = SbvNextEx((tagBV *)t->field_24, it)) {
                tagSYM *m = SymKeyToSym(k);
                for (; m; m = m->equivNext)
                    SbvSetBit(def, m->key);
            }
            SbvSetBit(def, -2);
        }
    }
}
