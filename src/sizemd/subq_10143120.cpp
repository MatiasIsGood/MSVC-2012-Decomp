// @ 0x10143120 open 83%
// SmdDeleteHalfInit(Tuple *t) from sizemd.obj: walks t's source list and removes a
// half-initialization instruction when it really initializes the same value.
class Tuple;

class SYM {
public:
    char field_0[0x18];
    Tuple *definition;         // 0x18
    char field_1c[0x1d];
    unsigned char field_39;    // 0x39
};

class Tuple { public:
    Tuple *next;               // 0x00
    char field_4[4];
    unsigned long opcode;      // 0x08
    unsigned char kind;        // 0x0c
    char field_d[0xb];
    Tuple *field_18;           // 0x18
    unsigned field_1c;         // 0x1c
    char field_20[4];
    SYM *sym;                  // 0x24
    int value;                 // 0x28
    char field_2c[4];
    Tuple *src;                // 0x30
    Tuple *dst;                // 0x34
    static void Remove(Tuple *, int);
    static void RemoveSrc(Tuple *, Tuple *);
};

Tuple *SmdDeleteHalfInit(Tuple *t)
{
    Tuple *result = t->field_18;
    for (Tuple *p = t->src ? t->src->next : 0; p != 0; p = p->next) {
        if (p->field_1c & 0x80)
            continue;
        if (!((1 << p->kind) & 6))
            return result;
        SYM *s = p->sym;
        if (!s->definition)
            return result;
        if (0x40 - s->field_39 > 8)
            return result;
        Tuple *q = t->dst;
        if (q->kind != 1)
            return result;
        if (q->sym->field_1c != 0)
            return result;
        if (q->value != p->value)
            return result;
        Tuple *def = s->definition;
        if (def->opcode != 0x510)
            return result;
        Tuple *src = def->src;
        if (src->kind != 7)
            return result;
        SYM *sym2 = def->dst->sym;
        if (sym2->field_1c != 0)
            return result;
        if (def == result) {
            result = def->field_18;
            Tuple::Remove(def, 1);
            Tuple::RemoveSrc(t, p);
        }
    }
    return result;
}
