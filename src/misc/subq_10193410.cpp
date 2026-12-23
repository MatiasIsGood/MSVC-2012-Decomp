// MscNewLeafForLVO: a leaf that refers to oldSym's object, rewritten to refer to replacement instead.
struct tagSYMBOL;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;       // 0x08
    unsigned char kind;         // 0x0c
    char pad_0d[3];
    TupleType type;             // 0x10
    int field_14;
    Tuple *prev;                // 0x18
    union {
        int operandFlags;
        void *block;
    };                          // 0x1c
    int field_20;
    tagSYM *sym;                // 0x24
    int field_28;
    tagSYM *reg;                // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34

    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off,
                                      Tuple *a, Tuple *b, unsigned int n, unsigned char cc);
    static Tuple *__fastcall MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpUnary(unsigned long op, TupleType type, Tuple *a,
                                         void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall SetManagedInfoFromTuple(Tuple *dst, Tuple *src);
};

struct tagSYMBOL {
    char pad_0[0x42];
    unsigned char field_42;     // +0x42: bits 1..4 hold an alignCode
};

struct tagSYM {
    TupleType type;             // 0x00
    tagSYMBOL *symbol;          // 0x04
    unsigned char kind;         // 0x08
    char pad_09[3];
    tagSYM *base;               // 0x0c
    char pad_10[0x18];
    long offset;                // 0x28
    char pad_2c[4];
    unsigned char alignCode;    // 0x30  log2(alignment)+1
};

extern const unsigned long SymExtractOpcode[];
extern "C" unsigned __int64 __fastcall allshl(unsigned __int64, unsigned char);

// @ 0x10193410 open 85% frame: the profile's double-aligned frame (and esp,-8; c2force frame align on gives it), then PGO block order and regalloc (instr spilled vs ebx, r in edi vs stack, align in cl vs bh)
Tuple *__fastcall MscNewLeafForLVO(Tuple *instr, Tuple *leaf, tagSYM *oldSym, tagSYM *replacement,
                                   int create)
{
    Tuple *r = 0;
    if (leaf->kind == 2) {
        if (leaf->sym->base == oldSym) {
            if (create == 0)
                return leaf;
            r = Tuple::MakeSym(SymExtractOpcode[replacement->kind], replacement->type, replacement);
            if (leaf->sym->offset != 0) {
                r = Tuple::MakeTmpBinary(0x52c, leaf->type, r,
                                         Tuple::MakeIntConst(leaf->type, leaf->sym->offset),
                                         Tuple::InsertBefore, instr);
                r = r->dst;
            }
            {
                unsigned char align = leaf->sym->alignCode;
                tagSYMBOL *symbol = leaf->sym->base->symbol;
                if (symbol != 0) {
                    unsigned a = ((symbol->field_42 >> 1) & 0xf) + 1;
                    if ((__int64)1 << (a - 1) < 0x10 && (__int64)1 << (align - 1) >= 0x10)
                        align = (unsigned char)a;
                }
                r = Tuple::MakeIndir(0x4fe, leaf->type, 0, 0, r, 0, 0, align);
            }
            Tuple::SetManagedInfoFromTuple(r, leaf);
            if (leaf->operandFlags & 0x80)
                r = Tuple::MakeTmpUnary(0x510, r->type, r, Tuple::InsertBefore, instr)->dst;
        }
    } else if (leaf->kind == 3) {
        if (leaf->sym->base == oldSym) {
            if (create == 0)
                return leaf;
            r = Tuple::MakeSym(SymExtractOpcode[replacement->kind], leaf->type, replacement);
            if (leaf->sym->offset != 0) {
                r = Tuple::MakeTmpBinary(0x52c, leaf->type, r,
                                         Tuple::MakeIntConst(leaf->type, leaf->sym->offset),
                                         Tuple::InsertBefore, instr);
                r = r->dst;
            }
        }
    }
    return r;
}
