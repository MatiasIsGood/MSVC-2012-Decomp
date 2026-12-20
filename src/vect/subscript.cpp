// Subscripted-memory recognition in the vectoriser.
#include "vect.h"

Tuple *__fastcall VECT_GetSubscriptedMemref(Tuple *t, Subscript *&sub);

struct VectSym {
    char field_0[0x18];
    Tuple *field_18;
};

// @ 0x101b2c90 exact
Tuple *__fastcall VECT_GetSubscriptedMemref(Tuple *t, Subscript *&sub)
{
    if (((1 << t->kind) & 6) != 0) {
        VectSym *sym = (VectSym *)t->sym;
        Tuple *m = sym->field_18;
        if (m && m->opcode == 0x512) {
            Subscript *s = (Subscript *)m->field_14;
            m = m->src;
            sub = s;
            return m;
        }
    }
    sub = 0;
    return t;
}
