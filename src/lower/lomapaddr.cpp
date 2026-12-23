// Makes the address of a memory operand as a value.
enum tagMEMPOOL { MEMPOOL_0 };
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    union { unsigned bits; unsigned size : 12; };
    unsigned short Size() const { return bits & 0xfff; }
    unsigned Base() const { return bits & 0x1f000; }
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
    union { tagBLOCK *block; unsigned operandFlags; struct { unsigned scale : 4; }; };
    unsigned Scale() const { unsigned value = operandFlags & 0xf; __assume(value <= 0xf); return value; }
    unsigned short line;
    union { tagSYM *sym; struct { unsigned char size, mark; }; };
    union { __int64 value; struct {
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; }; }; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *);
};
struct tagSYM {
    int field_0[2];
    unsigned char kind;             // 0x08
    char field_9[0x5b];
};
extern TupleType g_103fa7b8;
// @ 0x100463c0 forced 0,1,2,3,4,5,16,17,13,15,6,8,9,10,12,11/7,14; frame align pad
Tuple *LoMapAddr(Tuple *t)
{
    Tuple *address;
    switch (t->kind) {
    case 1:
        address = Tuple::MakeDataAddr(t->sym->kind == 7 ? 0x4fd : 0x4fc, t->sym);
        break;
    case 2:
        address = Tuple::MakeDataAddr(t->opcode, t->sym);
        break;
    default:
        if (t->opcode == 0x4fe && !t->field_38 && !t->indirect)
            address = Tuple::Copy(t->src, MEMPOOL_0);
        else if (t->opcode == 0x504)
            address = Tuple::MakeIntConst(g_103fa7b8, t->field_38);
        else {
            Tuple *base = t->src;
            if (base)
                base = Tuple::Copy(base, MEMPOOL_0);
            Tuple *index = t->dst;
            if (index)
                index = Tuple::Copy(index, MEMPOOL_0);
            address = Tuple::MakeEa(t->opcode, g_103fa7b8, t->indirect, t->field_38, base, index);
            address->scale = t->Scale();
        }
    }
    return address;
}
