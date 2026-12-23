// RdrConstantVectorInitToIntrin (reader.obj): turn a constant vector initializer into an intrinsic.
// Reconstructed from the listing; declarations follow the neighbours in src/reader/.

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM;
struct tagSYMBOL;

class Tuple {
public:
    void *field_0;                                 // 0x00
    Tuple *next;                                   // 0x04
    int opcode;                                    // 0x08
    unsigned char kind;                            // 0x0c
    char field_d[3];
    TupleType type;                                // 0x10
    int field_14;                                  // 0x14
    Tuple *prev;                                   // 0x18
    int field_1c;                                  // 0x1c
    char field_20[4];
    tagSYM *sym;                                   // 0x24
    Tuple *field_18;                               // 0x18
    int field_28;                                  // 0x28
    int field_2c;                                  // 0x2c
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34
};

struct TypeNode {
    char pad_0[0x30];
    unsigned char field_30;                        // 0x30
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                            // 0x8
    char pad_9[3];
    TypeNode *field_c;                             // 0xc
    char pad_10[0x18];
    Tuple *field_18;                               // 0x18
    int field_28;                                  // 0x28
};

unsigned __int64 __fastcall allshl(unsigned __int64, unsigned char);
unsigned MscGetMaximumVectorSize();
Tuple *__fastcall RdrConstantVectorInitHelper(Tuple *, unsigned, unsigned, unsigned);
Tuple *__fastcall MakeTmpReg(TupleType);
Tuple *__fastcall MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *));
Tuple *__fastcall MakeSym(unsigned long, TupleType, tagSYM *);
Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, unsigned long, TupleType, int);
unsigned long __fastcall MapOpcode(unsigned long);
Tuple *__fastcall ReplaceDst(Tuple *, Tuple *);
Tuple *__fastcall AppendSrc(Tuple *, Tuple *);
extern const unsigned long SymExtractOpcode[];
extern void InsertAfter(Tuple *, Tuple *);

class Init {
public:
    char field_0[0xc];
    unsigned field_c;
    Init(unsigned, unsigned, unsigned);
};

// @ 0x1004f200 open 72% other: the early kind checks, the vector length computation (allshl/MscGetMaximumVectorSize), the element-size division, the type dispatch to an opcode, the RdrConstantVectorInitHelper call and the MakeTmpReg/MakeIntrinsic/MakeSym/MakeUnary sequence are in place; the exact opcode chain and the final loop's bookkeeping differ
void __fastcall RdrConstantVectorInitToIntrin(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    unsigned char k = src->kind;
    if (k != 7 && k != 8)
        return;
    Tuple *dst = t->dst;
    if (dst->kind != 2)
        return;
    tagSYM *sym = dst->sym;
    unsigned char width = sym->field_c->field_30;
    int count = sym->field_28;
    int length = (int)allshl(1, width - 1);
    if (length < 0x10) {
        length = MscGetMaximumVectorSize();
        if (length == 0)
            return;
    } else {
        int max;
        do {
            max = MscGetMaximumVectorSize();
        } while (length < max);
        length = max;
    }
    if (count % length != 0)
        return;
    unsigned type = t->type.bits;
    int size = type & 0xfff;
    if (type < 0x1001)
        return;
    unsigned opcode;
    if (type == 0x1008 || type == 0x1004 || type <= 0x1002) {
        Init init(0xe, length, count);
        unsigned r = init.field_c;
        switch (r) {
        case 0xc010: opcode = 0x546; break;
        case 0xc020: opcode = 0x30d; break;
        case 0xd020: opcode = 0x1fe; break;
        case 0xd030: opcode = 0x30f; break;
        default:
            switch (type) {
            case 0x1001: opcode = 0x83b; break;
            case 0x1002: opcode = 0x83c; break;
            case 0x1004: opcode = 0x83d; break;
            case 0x1008: opcode = 0x83e; break;
            default: return;
            }
            break;
        }
    } else if (type == 0x5004) {
        opcode = 0x30e;
    } else if (type == 0x5008) {
        opcode = 0x839;
    } else {
        return;
    }
    Tuple *init = RdrConstantVectorInitHelper(t, opcode, length, count);
    if (init == 0)
        return;
    Tuple *tmp = MakeTmpReg(t->type);
    Tuple *intrin = MakeIntrinsic(0x50d, t->type, 0, 0, 0, 0, init, InsertAfter);
    tmp->sym->field_18 = intrin;
    tagSYM *eq = SymMakeEquiv(dst->sym, length, t->type, 0);
    Tuple *symTuple = MakeSym(SymExtractOpcode[eq->kind], t->type, eq);
    MakeUnary(0x510, t->type, tmp, symTuple, InsertAfter, intrin);
    int n = count / size;
    if (n > 0) {
        Tuple *p = init;
        do {
            Tuple *r = MakeTmpReg(t->type);
            ReplaceDst(p, r);
            r->sym->field_18 = p;
            p->opcode = MapOpcode(0x50d);
            p->src->type.bits = t->type.bits;
            p->type.bits = t->type.bits;
            AppendSrc(p, r);
        } while (--n != 0);
        *out = p;
    }
}



