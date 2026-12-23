// @ 0x10093630 open
// tuple.obj: make a binary instruction (two sources, the second with a continuation), recycling a tuple node.
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned, unsigned);
extern const int Vex_Opcodes[];
class Tuple;
extern __declspec(thread) Tuple *tls_7fc;
extern __declspec(thread) unsigned short tls_dcbc;

struct tagMOD {
    char field_0[0x364];
    unsigned char vex;
};
extern __declspec(thread) tagMOD *tls_850;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind, flags, allocationFlags, condition;  // 0x0c
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line, field_22;                  // 0x20
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src, *dst;                               // 0x30, 0x34
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                             void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};
class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_38, field_3c;
    OpTuple() : Tuple(12) {}
};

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

__forceinline unsigned long mappedOpcode(unsigned long op)
{
    if (tls_850->vex && op - 1 <= 0x4f3)
        op = Vex_Opcodes[op];
    return op;
}

// The mask in a local, returned by value, keeps the full-width `and` of the original.
static __forceinline unsigned MemRefMask(const Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// Give the first memory reference of a leaf list its registers.
static __forceinline void AppendListMemRefRegs(Tuple *instr, Tuple *list)
{
    for (Tuple *p = list; p; p = p->next) {
        if (!MemRefMask(p))
            continue;
        if (!(p->operandFlags & 0x8000))
            Tuple::AppendSrcMemRefRegs(instr, p);
        break;
    }
}

Tuple *Tuple::MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                         void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where)
{
    OpTuple *t = allocateTuple<OpTuple>(tls_7fc);
    t->flags |= 1;
    t->opcode = mappedOpcode(op);
    t->type = type;
    t->dst = UseLeaf(a);
    t->src = UseLeaf(b);
    t->src->next = UseLeaf(c);
    AppendListMemRefRegs(t, t->src);
    AppendListMemRefRegs(t, t->dst);
    if (fn)
        fn(where, t);
    t->line = tls_dcbc;
    return t;
}
