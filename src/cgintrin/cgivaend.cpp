// Lowers va_end: stores a null pointer in the argument list variable.
struct tagSYM;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char field_d;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned flags;
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;
    __int64 value;
    Tuple *src;
    Tuple *dst;
    int field_38[4];
    unsigned short intrinNum;
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
};
extern TupleType g_103fa5bc;
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
};
unsigned long LoMOVorLEA(Tuple *leaf);

extern const unsigned long SymExtractOpcode[];
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long opcode, long offset);
// @ 0x1024f7e0 forced frame align on; reg _pointer$1 edx; reg t296 eax
Tuple *CgiVaEnd(Tuple *t, Tuple **args)
{
    Tuple *list;
    Tuple *pointer = args[0];
    if (pointer->kind == 3) {
        tagSYM *sym = SymMakeEquiv(args[0]->sym, g_103fa5bc, 8, 0);
        list = Tuple::MakeSym(SymExtractOpcode[sym->kind], g_103fa5bc, sym);
    } else {
        Tuple *move = Tuple::MakeUnary(LoMOVorLEA(args[0]), g_103fa5bc, Tuple::MakeTmpVar(g_103fa5bc), pointer, Tuple::InsertBefore, t);
        list = Tuple::MakeIndir(0x4fe, g_103fa5bc, 0, 0, move->dst, 0, 1, 0xff);
    }
    return Tuple::MakeUnary(0x13b, g_103fa5bc, list, Tuple::MakeIntConst(g_103fa5bc, 0), Tuple::InsertBefore, t);
}
