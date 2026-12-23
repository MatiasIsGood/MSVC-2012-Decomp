// build: ltcg
// Fixing up front-end tuples for ldobj arguments.

struct tagSYM;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;                                   // bits 12..16: the base type
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// Only what this file calls (include/tuple.h declares Copy with another type for the pool).
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned operandFlags;                           // +0x1c
    unsigned short line, field_22;
    tagSYM *sym;
    unsigned field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    unsigned char field_3c;

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void Free(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *list);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *a, Tuple *b,
                            unsigned pas, unsigned char);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *replacement);
    static void Unlink(Tuple *t);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;                              // +8
    char field_9[0x18 - 9];
    void *field_18;
};
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
    unsigned short flags;                            // +0xc
};
enum { KIND_INDIR = 6 };

extern TupleType g_103ea4cc;
Tuple *RdrTopStackDst(tagTUPSTACK *stack, int, TupleType type);
Tuple *RdrUnextract(tagTUPSTACK *stack, unsigned char *, unsigned char *);

// Tuple::Unlink as in src/tuple/splice.cpp: the link sees that it leaves ecx alone.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// @ 0x101e1de0 exact
void RdrFixLdObjArgs(tagTUPSTACK *stack)
{
    Tuple *t = stack->tail;
    if (t->type.BaseType() == 6 || t->type.BaseType() == 7) {
        stack->tail = t->prev;
        Tuple::Unlink(t);
        Tuple *src = t->src;
        Tuple::UnlinkSrc(t, src);
        Tuple::Free(t);
        Tuple::InsertListAfter(stack->tail, src, 0);
        stack->tail = src;
        unsigned char a, b;
        RdrUnextract(stack, &b, &a);
        Tuple *value = RdrTopStackDst(stack, 0, g_103ea4cc);
        stack->tail = Tuple::MakeTmpUnary(0x50d, value->type, value, Tuple::InsertListAfter, stack->tail);
    }
}
