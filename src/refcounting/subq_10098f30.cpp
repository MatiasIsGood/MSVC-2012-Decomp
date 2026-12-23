// Completes the reference-counting instruction the inliner made from a copy.
class Tuple;
struct tagARGMAP {
    char field_0[0xc];
    int field_c;            // 0x0c
};
class RefCounting {
public:
    static void __fastcall CompleteRefInstrFromInliner(Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e, tagARGMAP *map);
};
class Tuple {
public:
    char field_0[4];
    Tuple *next;            // 0x04
    int opcode;             // 0x08
    char field_c[0xc];
    Tuple *field_18;        // 0x18
    char field_1c[0x14];
    Tuple *src;             // 0x30
};

// @ 0x10098f30 open 7%
void __fastcall RefCounting::CompleteRefInstrFromInliner(Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e, tagARGMAP *map)
{
    Tuple *t = c;
    Tuple *s = t->field_18;
    if (s->opcode == 0x52b) {
        t = s;
        s = s->field_18;
    }
    if (map) {
        if (map->field_c == 0)
            map->field_c = s->opcode;
    }
}
