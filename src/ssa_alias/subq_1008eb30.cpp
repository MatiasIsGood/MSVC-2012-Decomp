// @ 0x1008eb30 open 58% other: the 2012 body is much bigger than the 2005 SsaGoptPartial (opcode map changed, WVM/TLS 0x114c0 gate, RegAttrib and SsaPotentialPRE paths); the outer block/tuple walk matches
// SsaGoptPartial (ssa_alias.obj): for every operand in the function, cut the links to phis marked
// useless, and mark more phis useless. 2005: MSVC-2005-Decomp/c2/ssa_alias.c:1760.

struct tagBLOCK;
struct tagGRAPH {
    char field_0[4];
    tagBLOCK *last;                                 // 0x04
};
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;                                // 0x08
};

class Tuple {
public:
    void *field_0;                                  // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char field_f;
    int field_10;
    int value;                                      // 0x14: SSA value, low 2 bits its tag
    Tuple *prev;                                    // 0x18
    char field_1c[8];
    unsigned char field_24;                         // 0x24
    unsigned char field_25;                         // 0x25
    char field_26[2];
    struct tagSYM *field_28;                        // 0x28
    char field_2c[4];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};

struct tagBLOCK {
    char field_0[4];
    tagBLOCK *prev;                                 // 0x04
    char field_8[0x14];
    Tuple *first;                                   // 0x1c
    Tuple *end;                                     // 0x20
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;                             // 0x08
    char field_9[0x17];
    unsigned number;                                // 0x20
};

extern unsigned char RegAttrib[];

void __fastcall SsaPotentialPRE(Tuple *t1, Tuple *t2);

void __fastcall SsaGoptPartial(tagFUNC *f)
{
    tagBLOCK *b;

    for (b = f->graph->last; b != 0; b = b->prev) {
        Tuple *first = b->first;
        Tuple *t = b->end->prev;

        while (t != first) {
            Tuple *prev = t->prev;
            if ((t->flags & 1) &&
                !(t->kind == 0x15 && t->opcode == 0x555) &&
                t->opcode != 0x547 && t->opcode != 0x54e &&
                t->opcode != 0x54d && t->opcode != 0x54c &&
                (t->opcode == 0x577 || t->opcode == 0x574 || t->opcode == 0x58f ||
                 t->opcode == 0x583 || t->opcode == 0x571 || t->opcode == 0x56f ||
                 t->opcode == 0x573 || t->kind != 0x14 || t->opcode == 0x555)) {
                Tuple *l;
                unsigned w;
                for (l = t->src; l != 0; l = l->next) {
                    if (((1 << l->kind) & 0x66) || (t->opcode == 0x529 && l->kind == 7)) {
                        Tuple *d;
                        Tuple *p;
                        if ((l->value & ~3) != 0)
                            SsaPotentialPRE(l, t);
                        d = (Tuple *)(l->value & ~3);
                        if (d != 0 && (d->value & 3) == 1 && (p = (Tuple *)(d->value & ~3)) != 0 &&
                            p->opcode == 0x529 && p->field_24 != 0)
                            l->value = 0;
                    }
                }
                w = t->value;
                if ((w & 3) == 0 && w != 0 && (((Tuple *)w)->value & 3) == 1) {
                    Tuple *p = (Tuple *)(((Tuple *)w)->value & ~3);
                    if (p != 0 && p->opcode == 0x529 && p->field_24 != 0)
                        t->value = 0;
                }
            }
            t = prev;
        }
    }
}
