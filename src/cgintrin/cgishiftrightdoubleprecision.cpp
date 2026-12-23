// Expands a double-precision right shift through a temporary of the result type.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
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
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTernary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
};
extern TupleType g_103fa5dc;
Tuple *LoMakeTmpVarReg(TupleType);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *);
Tuple *LoAssignResult(Tuple *, Tuple *, Tuple *);
// @ 0x1024edf0 exact
Tuple *CgiShiftRightDoublePrecision(Tuple *t, Tuple **const args)
{
    if (!t->dst)
        return t->next;
    TupleType type = t->type;
    Tuple *low = args[0];
    Tuple *high = args[1];
    Tuple *count = LoForceOprToType(args[2], g_103fa5dc, t);
    Tuple *result = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(0x13b, type, result, low, Tuple::InsertBefore, t);
    Tuple::MakeTernary(0x28b, type, result, result, high, count, Tuple::InsertBefore, t);
    return LoAssignResult(t->dst, result, t);
}
