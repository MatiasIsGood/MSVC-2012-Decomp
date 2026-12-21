// Turn a partial move between XMM registers into a move of the whole registers.
struct tagSYM {
    char pad_0[0x20];
    unsigned field_20;                                 // register number
};
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    void *vtable;                                      // 0x00
    Tuple *next;                                       // 0x04
    unsigned opcode;                                   // 0x08
    unsigned char kind, flags, field_e, condition;     // 0x0c
    TupleType type;                                    // 0x10
    int field_14;                                      // 0x14
    Tuple *prev;                                       // 0x18
    tagBLOCK *block;                                   // 0x1c
    unsigned short line, field_22;                     // 0x20
    int field_24;                                      // 0x24
    tagSYM *sym;                                       // 0x28
    int field_2c;                                      // 0x2c
    Tuple *src;                                        // 0x30
    Tuple *dst;                                        // 0x34

    static Tuple *__fastcall MakePhysReg(unsigned long, TupleType);
    static Tuple *__fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static void __fastcall RemoveSrc(Tuple *, Tuple *);
    static void __fastcall Remove(Tuple *, int);
};

extern TupleType g_103fa2b8;
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
unsigned long __fastcall MapOpcode(unsigned long);

// Two helpers that take the register symbol give the original's four compares in memory (docs/codegen.md).
static __forceinline bool IsXmmReg(tagSYM *s) { return s->field_20 >= 0x70 && s->field_20 <= 0x7f; }
static __forceinline bool IsWideReg(tagSYM *s) { return s->field_20 >= 0x90 && s->field_20 <= 0x15f; }
#define IS_XMM(x) ((x)->kind == 1 && (IsXmmReg((x)->sym) || IsWideReg((x)->sym)))

// @ 0x101a7da0 open 85% layout: the profile put the opcode chain and the test of the second source in the cold area, where the original reads t->src->next and its symbol again before each of the four compares; Remove is called with ecx only there
void __fastcall LgoMakeFullRegMov(Tuple *t)
{
    switch (t->opcode) {
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (t->src->next && IS_XMM(t->src->next))      // the old value of the parts that were not written
            Tuple::RemoveSrc(t, t->src->next);
        break;
    case 0x33f:
        Tuple::RemoveSrc(t, t->src->next);
        break;
    default:
        Tuple::RemoveSrc(t, t->src->next);
        break;
    }

    Tuple *dst = Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(t->dst->sym, 0)->field_20, g_103fa2b8);
    Tuple *src = Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(t->src->sym, 0)->field_20, g_103fa2b8);
    if (dst->sym == src->sym) {
        Tuple::Remove(t, 0);
        return;
    }
    t->opcode = MapOpcode(0x13d);
    Tuple::ReplaceDst(t, t->dst, dst);
    Tuple::ReplaceSrc(t, t->src, src);
}
