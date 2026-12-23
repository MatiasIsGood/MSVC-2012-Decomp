// build: ltcg
// Folds volatile load/store pairs into the neighbouring memory operation.
struct tagFUNC;

class TupleType {
public:
    unsigned bits;
    int IsCompatibleWith(TupleType other) const;
};

class Tuple {
public:
    char pad_00[4];
    Tuple *next;             // 0x04
    unsigned long opcode;    // 0x08
    unsigned char kind;      // 0x0c
    unsigned char flags;     // 0x0d
    char pad_0e[2];
    TupleType type;          // 0x10
    char pad_14[4];
    Tuple *prev;             // 0x18
    char pad_1c[8];
    struct tagSYM *sym;      // 0x24
    char pad_28[8];
    Tuple *src;              // 0x30
    Tuple *dst;              // 0x34
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static void __fastcall Remove(Tuple *t, int how);
    static Tuple *__fastcall ReplaceSrcMemOpt(Tuple *instr, Tuple *appear, Tuple *replacement);
    static Tuple *__fastcall ReplaceDstMemOpt(Tuple *instr, Tuple *appear, Tuple *replacement);
};

struct tagSYM {
    char pad_00[0x18];
    Tuple *field_18;         // 0x18: the tuple that defines/uses the symbol
};

struct tagFLOWGRAPH;
struct tagBLOCK {
    tagBLOCK *next;          // 0x00
    tagBLOCK *prev;          // 0x04
    char pad_08[0x14];
    Tuple *marker;           // 0x1c
    Tuple *last;             // 0x20
};
struct tagFUNC {
    char pad_00[8];
    tagFLOWGRAPH *graph;     // 0x08
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

unsigned long __fastcall MapOpcode(unsigned long op);
int MscMovableInRange(Tuple *t, Tuple *range, Tuple *other);

// Keeps the mask in a local so c2 keeps the `and` instead of folding it into a `test`.
static __forceinline int MaskKind(unsigned char kind, int bits)
{
    int mask = (1 << kind) & bits;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100974a0 open 83%
void __fastcall MscConvertVolatileOps(tagFUNC *f)
{
    Tuple *end = f->graph->last->last;
    Tuple *t = f->graph->first->marker->next;
    if (t == end)
        return;
    do {
        Tuple *nx = t->next;
        if (t->flags & 1) {
            unsigned op = t->opcode;
            if (op == 0x511 || op == 0x527) {
                Tuple *src2 = t->dst;
                int isReg = (1u << t->kind) & 0x2000;
                unsigned nop = (isReg ? 0x15 : 0) + 0x510;
                t->opcode = MapOpcode(nop);
                if (!MaskKind(src2->kind, 6) || src2->sym->field_18 == 0) {
                    Tuple *s = t->src;
                    if (MaskKind(s->kind, 6)) {
                        Tuple *use = (Tuple *)s->sym->field_18;
                        if (use != 0 && (use->opcode == t->opcode || op == t->opcode)) {
                            if (t->src->type.IsCompatibleWith(use->dst->type) &&
                                MscMovableInRange(use->next, t->prev, t) != 0) {
                                Tuple::ReplaceDstMemOpt(use, use->dst, t->dst);
                                Tuple::Remove(t, 0);
                            }
                        }
                    }
                } else {
                    int nop2 = ((1u << t->kind) & 0x2000) ? 0x17 : 0;
                    nop2 += 0x50d;
                    Tuple *idx;
                    Tuple *use = Tuple::FindUse(t, &idx);
                    unsigned uop = use->opcode;
                    if ((uop == t->opcode || uop == nop2 || uop == 0x528 || uop == op) && idx == use->src) {
                        Tuple *s = t->src;
                        if (idx->type.IsCompatibleWith(s->type) &&
                            MscMovableInRange(t->next, use->prev, t) != 0) {
                            Tuple::ReplaceSrcMemOpt(use, idx, s);
                            Tuple::Remove(t, 0);
                        }
                    }
                }
            }
        }
        t = nx;
    } while (t != end);
}
