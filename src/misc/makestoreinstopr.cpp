// Builds a store operand tuple (either an indirect memory reference or an equivalent symbol).
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    char pad_00[0x08];
    unsigned long opcode;  // 0x08
    unsigned char kind;    // 0x0c
    char pad_0d[0x17];
    tagSYM *sym;           // 0x24
    __int64 value;         // 0x28  (an address, for kind 7)
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b, unsigned int scale, unsigned char flags);
};

tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long n, long off);

// @ 0x1016e290 forced 0,3,5,6/1,4,2
Tuple *__fastcall MscMakeStoreInstOpr(Tuple *t, TupleType type, int a3, unsigned int a4, unsigned char a5)
{
    (void)a3;
    // 1,2 are the two store-indirect forms.
    unsigned long forms = (1u << t->kind) & 6;
    if (forms)
        return Tuple::MakeIndir(0x4fe, type, 0, 0, t, 0, a4, a5);
    if (t->kind == 7) {
        __int64 address = t->value;
        return Tuple::MakeIndir(0x504, type, 0, (long)address, 0, 0, a4, a5);
    }
    tagSYM *eq = SymMakeEquiv(t->sym, type, 0, 0);
    return Tuple::MakeSym(t->opcode, type, eq);
}
