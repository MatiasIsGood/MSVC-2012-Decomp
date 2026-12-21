// PpCanDeleteUseMov (peeps.obj): may the definition moves from t up to the use u be deleted? They may when no
// instruction between them writes something that interferes with u's destination; a destination that is a register
// (kind 1) naming a symbol of class 1 can never be written, and one of a register or a leaf (kinds 1 and 2) whose
// symbol is not of class 3 needs the moves to be of the low 12 bits of u's type.
class Tuple;

enum { TUPLE_IS_INSTR = 1 };
enum { KIND_REG = 1 };

// A symbol as the peepholes read it: the byte at 8 says what kind of symbol it is.
struct tagSYM {
    int field_0, field_4;
    union { int field_8; unsigned char byte_8; };
};

class Tuple {
public:
    void *vtable;                           // 0x00
    Tuple *next;                            // 0x04
    unsigned opcode;                        // 0x08
    unsigned char kind;                     // 0x0c
    unsigned char flags;                    // 0x0d: TUPLE_IS_INSTR
    char pad_e[2];
    union { unsigned type; unsigned short lowType; };   // 0x10
    char pad_14[0x10];
    union { int field_24; tagSYM *sym; };   // 0x24
    union { int field_28; tagSYM *reg; };   // 0x28
    char pad_2c[4];
    Tuple *src;                             // 0x30
    Tuple *dst;                             // 0x34
};

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// The mask in a local, returned by value, keeps the full-width `and` of the original (docs/codegen.md).
static __forceinline int regKindMask(Tuple *operand)
{
    int mask = (1 << operand->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10081420 forced 0,1,2,5,6,7,8,19,20,9,10,11,12,13,14,15,16,17,18,22,23,24,3,4,21
int __fastcall PpCanDeleteUseMov(Tuple *t, Tuple *u)
{
    Tuple *d = u->dst;
    // The kind is read through u->dst here: so the compiler compares it in memory and loads it again for the mask
    // below, as the original does; through d it would keep the one load.
    if (u->dst->kind == KIND_REG && d->reg && d->reg->byte_8 == 1 && d->sym->byte_8 == 1)
        return 0;
    if (!(regKindMask(d) && d->sym->byte_8 == 3) && ((t->lowType ^ u->lowType) & 0xfff))
        return 0;
    for (;; t = t->next) {
        if (t == u)
            return 1;
        if (!(t->flags & TUPLE_IS_INSTR))
            return 0;
        for (Tuple *s = t->src; s; s = s->next)
            if (ItfPartialInterf(d, s))
                return 0;
        for (Tuple *s = t->dst; s; s = s->next)
            if (ItfPartialInterf(d, s))
                return 0;
    }
}
