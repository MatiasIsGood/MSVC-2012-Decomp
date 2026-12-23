// @ 0x100640c0 open 81%
// misc.obj: where only one side of a tuple is volatile, volatilize it or drop the global-memory set.

enum { KIND_PAS = 0x0b };

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    int type;                       // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    int field_1c;                   // 0x1c
    int field_20;                   // 0x20
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static int HasVolatile(Tuple *t);
    static int HasVolatileDst(Tuple *t);
    static int HasVolatilePASSrc(Tuple *t);
    static int HasVolatilePASDst(Tuple *t);
    static Tuple *Volatilize(Tuple *t, int a);
    static void RemoveVolatilePASes(Tuple *t, int a);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                  // 0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;            // 0x08
};

void __fastcall MscVolatileCleanup(tagFUNC *f)
{
    for (Tuple *t = f->graph->first->marker; t; t = t->next) {
        Tuple *l;
        if (!(t->flags & 1))
            continue;
        for (l = t->dst; l; l = l->next) {
            if (Tuple::HasVolatile(l)) {
                if (Tuple::HasVolatilePASSrc(t))
                    Tuple::RemoveVolatilePASes(t, 1);
                else
                    Tuple::Volatilize(t, 0);
            }
        }
        for (l = t->src; l; l = l->next) {
            if (Tuple::HasVolatile(l)) {
                if (!Tuple::HasVolatilePASDst(t))
                    Tuple::Volatilize(t, 0);
            }
        }
        for (l = t->src; l; l = l->next)
            if (l->kind == KIND_PAS && (l->field_1c & 0x100)) {
                if (!Tuple::HasVolatileDst(t))
                    Tuple::RemoveVolatilePASes(t, 1);
                break;
            }
        for (l = t->dst; l; l = l->next)
            if (l->kind == KIND_PAS && (l->field_1c & 0x100)) {
                if (!Tuple::HasVolatile(t))
                    Tuple::RemoveVolatilePASes(t, 0);
                break;
            }
    }
}
