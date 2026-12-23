// build: /Zc:wchar_t-
// Tuple::MakeIndir from tuple.obj: allocate an indirect (memory reference) tuple.

struct tagSYM;

enum tagMEMPOOL { MP_HEAP = 0, MP_LOOP = 33 };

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
    Tuple *next;                                   // 0x04
    unsigned long opcode;                          // 0x08
    unsigned char kind, flags, allocationFlags, condition; // 0x0c
    TupleType type;                                // 0x10
    char field_14[8];                              // 0x14
    unsigned operandFlags;                         // 0x1c
    unsigned short line, field_22;                 // 0x20
    tagSYM *sym;                                   // 0x24

    Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
};

class IndirTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_28;                             // 0x28
    tagSYM *symbol;                                // 0x2c
    Tuple *base, *index;                           // 0x30, 0x34
    long displacement;                             // 0x38
    unsigned field_3c;                             // 0x3c
    IndirTuple() : Tuple(6) {}
};

inline void *__cdecl operator new(unsigned, void *p) { return p; }

extern "C" unsigned long __readfsdword(unsigned long);
extern "C" int tls_index;
extern "C" void *__cdecl memset(void *, int, unsigned);
char *getmem(unsigned, unsigned);
extern unsigned Vex_Opcodes[];

struct VexState {
    char pad_0[0x364];
    unsigned char field_364;                       // 0x364
};

struct TlsTuple {
    char pad_0[0x7fc];
    Tuple *freeList;                               // 0x7fc
    char pad_800[0x850 - 0x800];
    VexState *field_850;                           // 0x850
};

// @ 0x100643e0 open 78% regalloc: allocation/TLS prologue and the align computation differ in registers and block placement (Vex block inline vs cold, index block out of line in the original); /O2, /Ob1 and ltcg were tried and are no better
Tuple *Tuple::MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off,
                        Tuple *base, Tuple *index, unsigned reg, unsigned char size)
{
    TlsTuple *tls = (TlsTuple *)((void **)__readfsdword(0x2c))[tls_index];
    Tuple *free = tls->freeList;
    IndirTuple *t;

    if (free) {
        tls->freeList = free->next;
        memset(free, 0, 0x40);
        t = (IndirTuple *)free;
    } else {
        t = (IndirTuple *)getmem(0, 0x40);
    }
    t->allocationFlags |= 1;
    new (t) IndirTuple;
    if (tls->field_850->field_364 != 0) {
        if ((unsigned)(op - 1) <= 0x4f3)
            op = Vex_Opcodes[op];
    }
    t->opcode = op;
    t->type = type;
    t->symbol = sym;
    t->displacement = off;
    t->field_28 = reg;
    if (base) {
        base = UseLeaf(base);
        base->operandFlags |= 0x80;
        t->base = base;
    }
    if (index) {
        index = UseLeaf(index);
        index->operandFlags |= 0x80;
        t->index = index;
    }
    if (size == 0xff) {
        unsigned sz = type.bits & 0xfff;
        unsigned a = 0;
        unsigned n = sz ? sz * 2 - 1 : 4;
        do {
            a++;
            n >>= 1;
        } while (n);
        a++;
        unsigned cls = (type.bits >> 0xc) & 0x1f;
        if ((cls == 6 || cls == 7) && ((__int64)1 << (a - 1)) > 8)
            a = 4;
        size = (unsigned char)a;
    }
    t->field_3c = size;
    t->field_3c = size;
    return t;
}




