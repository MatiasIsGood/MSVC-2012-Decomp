// @ 0x10079b10 open 89%
// wpatd.obj: alignment information for the operands of the instructions.

enum TyBaseType { TyBase6 = 6 };
enum TyFEAlign { TyAlignDefault = 0 };

class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
    friend void __fastcall WpaTDGenMemRefAlignInfoUseAux(struct tagFUNC *);
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    int field_1c;                   // 0x1c
    int field_20;                   // 0x20
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    Tuple *field_2c;                // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    char field_38[0x10];            // 0x38
    unsigned short intrinNum;       // 0x48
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

extern TupleType g_103f9864;
void __fastcall WpaTDAddAlignToIndir(tagFUNC *, Tuple *, Tuple *);
void __fastcall WpaTDAddAlignToIntrinsic(tagFUNC *, Tuple *, Tuple *, Tuple *, TupleType, int);
int __fastcall WpaTDIsOptionalAlignmentArg(Tuple *);

void __fastcall WpaTDGenMemRefAlignInfoUseAux(tagFUNC *func)
{
    Tuple *t = func->graph->first->marker;
    if (!t)
        return;
    do {
        if (t->flags & 1) {
            if (t->kind == 0x12) {
                switch (t->intrinNum) {
                case 0xaa:
                case 0xac:
                    if (WpaTDIsOptionalAlignmentArg(t->src->next->next->next)) {
                        WpaTDAddAlignToIntrinsic(func, t, t->src, t->src->next->next->next,
                                                 g_103f9864, 1);
                        WpaTDAddAlignToIntrinsic(func, t, t->src->next,
                                                 t->src->next->next->next->next, g_103f9864, 1);
                    }
                    break;
                case 0xad:
                    WpaTDAddAlignToIntrinsic(func, t, t->src, t->src->next->next->next,
                                             g_103f9864, 1);
                    break;
                case 0xba0:
                    WpaTDAddAlignToIntrinsic(func, t, t->src, t->src->next->next,
                                             TupleType(TyBase6, 0, TyAlignDefault), 0);
                    break;
                }
            } else {
                // The operands of dst and then those of src, in one walk.
                Tuple *arg = t->dst;
                int phase = 0;
                for (;;) {
                    if (!arg) {
                        if (phase++)
                            break;
                        arg = t->src;
                        if (!arg)
                            break;
                    }
                    if (arg->kind == 6)
                        WpaTDAddAlignToIndir(func, t, arg);
                    arg = arg->next;
                }
            }
        }
        t = t->next;
    } while (t);
}
