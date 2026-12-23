// cap.obj: the conditional-attribute promotion pass.

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;

struct Sym {
    char pad_0[0x18];
    Tuple *def;                                        // +0x18
};

class Tuple {
public:
    char pad_0[8];
    int opcode;                                        // 8
    unsigned char kind;                                // c
    char pad_d[3];
    TupleType type;                                    // 10
    char pad_14[4];
    Tuple *prev;                                       // 18
    char pad_1c[0x24 - 0x1c];
    Sym *sym;                                          // 24
    char pad_28[8];
    Tuple *src;                                        // 30
    Tuple *dst;                                        // 34

    static void ChangeSDSUtoSDMU(Tuple *t);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *src1, Tuple *src2,
                            void (__fastcall *func)(Tuple *, Tuple *), Tuple *arg);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *newdst);
    static void InsertAfter(Tuple *where, Tuple *t);
};

// @ 0x102230c0 forced frame align pad; reg s11 ecx
Tuple *CapChangeSDSUtoSDMU(Tuple *t)
{
    Tuple::ChangeSDSUtoSDMU(t);
    if (t->kind != 0xc) {
        Tuple *dst = t->dst;
        Tuple *tmp = Tuple::MakeTmpReg(dst->type);
        Tuple::MakeUnary(0x510, dst->type, dst, tmp, &Tuple::InsertAfter, t);
        Tuple::ReplaceDst(t, dst, tmp);
        tmp->sym->def = t;
    }
    return t->dst;
}
