// Predicates and small transformations from bgi.obj.
#include "fleet/bgi_s028.h"

// @ 0x101c8880 exact
int IsVaAList(Tuple *t, Tuple *t2)
{
    if (t->field_48 == 0xdd) {
        Tuple *b = t2->src;
        if (b->kind == 3) {
            Tuple *c = (Tuple *)b->field_24;
            if (*(unsigned char *)&c->opcode == 5) {
                if (HasVaAListName((tagSYM *)c))
                    return 1;
            }
        }
    }
    return 0;
}

// @ 0x101c5cf0 open regalloc: original caches t->field_1c in ESI and keeps t in ECX across calls
void ChangeToAddress(Tuple *t)
{
    unsigned f = t->field_1c;
    if (f & 0x100) {
        if (!IsVolatileAddr(t)) {
            t->field_1c = f & ~0x100u;
            ChangeToAddress(t);
        }
    }
    t->field_10 = (int)g_103e79a4;
}

// @ 0x101c63f0 exact
const char *ColorMemoryFunctionName(int len, PadType pad)
{
    if (len == 2) {
        if (pad == PAD_1) return g_10027dd4;
        return g_10027dec;
    }
    if (pad == PAD_1) return g_10027e00;
    return g_10027e18;
}
