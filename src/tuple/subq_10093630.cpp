// Tuple::MakeBinary: a binary OpTuple taken from the free list, with its operands
// attached, inserted, and finished (line stamp).
// The same shape as Tuple::MakeUnary (src/tuple/subq_100da230.cpp).

struct tagSYM;
struct tagMOD;
enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)(bits & 0xfff); }
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    unsigned field_14;
    Tuple *prev;
    unsigned operandFlags;
    union {
        struct { unsigned short line, field_22; };
        unsigned field_20;
    };
    tagSYM *sym;
    unsigned field_28;
    unsigned field_2c;
    Tuple *src, *dst;

    Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *AppendMemRefReg(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
};

class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_38;
    unsigned char predicate;
    OpTuple() : Tuple(12) {}
};

struct tagMOD {
    char field_0[0x364];
    unsigned char vex;              // +0x364
};

extern __declspec(thread) Tuple *tls_7fc;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) unsigned short tls_dcbc;
extern const int Vex_Opcodes[];

char *getmem(unsigned, unsigned);
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }

template<class T> __forceinline T *allocateTuple(Tuple *&freeList)
{
    Tuple *p = freeList;
    if (p) {
        freeList = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (Tuple *)getmem(0, sizeof(T));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) T;
}

static __forceinline unsigned long mappedOpcode(unsigned long op)
{
    if (tls_850->vex && op - 1 <= 0x4f3)
        op = Vex_Opcodes[op];
    return op;
}

static __forceinline Tuple *UseLeafInline(Tuple *leaf)
{
    unsigned mask = (1u << leaf->kind) & 0xffe;
    __assume(mask <= 0xffe);
    if (mask) {
        if (leaf->operandFlags & 0x40)
            leaf = Tuple::Copy(leaf, MP_HEAP);
        leaf->operandFlags |= 0x40;
    }
    return leaf;
}

static __forceinline int memRefKindMask(unsigned kind)
{
    int mask = (1u << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// What AppendSrcInstrMemRefRegs expands to here: for every memory reference operand,
// pull in its base and index registers.
static __forceinline void AppendInstrMemRefRegs(Tuple *t)
{
    for (Tuple *p = t->src; p; p = p->next) {
        if (memRefKindMask(p->kind) && !(p->operandFlags & 0x8000)) {
            Tuple *s = p->src;
            if (s && s->kind != 7) {
                s->operandFlags &= ~0x40;
                Tuple::AppendMemRefReg(t, s);
            }
        }
    }
    for (Tuple *p = t->dst; p; p = p->next) {
        if (memRefKindMask(p->kind) && !(p->operandFlags & 0x8000)) {
            Tuple *s = p->src;
            if (s && s->kind != 7) {
                s->operandFlags &= ~0x40;
                Tuple::AppendMemRefReg(t, s);
            }
        }
    }
}

// @ 0x10093630 open 83% regalloc: body matches the MakeUnary sibling structure (free-list OpTuple, mapped opcode, three UseLeaf operands, inlined mem-ref append, insert, line stamp); the original passes op in ecx and a in edx with the TupleType on the stack (LTCG custom convention) where ours passes the type in edx
Tuple *Tuple::MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                         Insert fn, Tuple *where)
{
    OpTuple *t = allocateTuple<OpTuple>(tls_7fc);
    t->flags |= 1;
    t->opcode = mappedOpcode(op);
    t->type = type;
    t->dst = UseLeafInline(a);
    t->src = UseLeafInline(b);
    t->src->next = UseLeafInline(c);
    AppendInstrMemRefRegs(t);
    if (fn)
        fn(where, t);
    t->line = tls_dcbc;
    return t;
}
