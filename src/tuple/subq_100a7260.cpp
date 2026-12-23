// Tuple::MakeTmpReg (tuple.obj): a temporary register symbol of the type, then a RegTuple operand
// for it taken from the thread's free list (zeroed) or from the pool.

class TupleType {
public:
    unsigned bits;
};

struct tagSYM {
    TupleType type;                        // 0x00
    void *symbol;                          // 0x04
    unsigned char storage;                 // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;                          // 0x0c
    tagSYM *nextEquiv;                     // 0x10
    unsigned field_14;                     // 0x14
    void *definition;                      // 0x18
    unsigned field_1c;                     // 0x1c
    unsigned long number;                  // 0x20
    long size;                             // 0x24
    long offset;                           // 0x28
    long frameOffset;                      // 0x2c
    unsigned char alignment;               // 0x30
    char field_31[3];
};

class Tuple {
public:
    virtual int debug() { return 0; }
    Tuple *next;                           // 0x04
    int opcode;                            // 0x08
    unsigned char kind;                    // 0x0c
    unsigned char flags;                   // 0x0d
    unsigned char field_e;                 // 0x0e
    unsigned char condition;               // 0x0f
    TupleType type;                        // 0x10
    int field_14;                          // 0x14
    Tuple *prev;                           // 0x18
    char field_1c[8];                      // 0x1c
    union { int field_24; tagSYM *sym; };   // 0x24
    union { int field_28; tagSYM *reg; };   // 0x28
    static Tuple *__fastcall MakeTmpReg(TupleType type);
};

class RegTuple : public Tuple {
public:
    virtual int debug() { return 1; }
};

struct ThreadState {
    unsigned char field_8[0x7ac - 8];
    Tuple *freeRegTuples;                  // 0x7ac
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;                     // 0x08
};
extern __declspec(thread) ThreadBlock tls_0;

tagSYM *__fastcall SymAlloc(unsigned char kind);
char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }

// Alignment is encoded as one plus the exponent.
static __forceinline unsigned char encodeAlignment(unsigned bytes)
{
    unsigned bits = 0;
    while (bytes >>= 1)
        ++bits;
    unsigned char result = (unsigned char)bits;
    return ++result;
}

// Returning a byte here keeps the saved alignment reload byte-sized.
static __forceinline unsigned char restrictAlignment(unsigned char alignment, TupleType type)
{
    if (((type.bits >> 12) & 0x1f) == 6 || ((type.bits >> 12) & 0x1f) == 7)
        if ((1i64 << (unsigned char)(alignment - 1)) > 8)
            return encodeAlignment(8);
    return alignment;
}

// @ 0x100a7260 open 90% regalloc: the original keeps a 2-slot frame and spills the temp symbol to [ebp-4] across the RegTuple allocation; ours holds it in a register, and the alignment computation and the free-list/pool tail are laid out twice
Tuple *__fastcall Tuple::MakeTmpReg(TupleType type)
{
    tagSYM *sym = SymAlloc(3);
    sym->type = type;
    sym->size = type.bits & 0xfff;
    sym->storage = 3;
    sym->base = sym;
    // Test the size in the low word before extracting it for the loop.
    unsigned char alignment = ((unsigned short)type.bits & 0xfff)
        ? encodeAlignment((type.bits & 0xfff) * 2 - 1) : encodeAlignment(8);
    sym->alignment = restrictAlignment(alignment, type);

    Tuple *p = tls_0.state.freeRegTuples;
    if (p) {
        tls_0.state.freeRegTuples = p->next;
        memset(p, 0, sizeof(RegTuple));
    } else {
        p = (Tuple *)getmem(0, sizeof(RegTuple));
    }
    __assume(p != 0);
    p->field_e |= 1;
    p->kind = 1;
    RegTuple *reg = ::new (p) RegTuple;
    reg->sym = sym;
    reg->reg = sym;
    reg->opcode = 0x4fb;
    reg->type = type;
    return (Tuple *)reg;
}
