enum TyBaseType { IntegerType = 2 };
enum TyFEAlign { DefaultAlign = 0 };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, DefaultAlign); }
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM { char field_0[8]; unsigned char kind; };
class Tuple {
public:
    char field_0[8];
    unsigned long opcode;
    unsigned char kind;
    TupleType type;
    char field_14[0x14];
    tagSYM *reg;
    int field_2c;
    Tuple *src, *dst;
    static void SetKind(Tuple *, unsigned char);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static void ChangeMbOpToOp(Tuple *, unsigned long);
};
unsigned long MapOpcode(unsigned long);

// @ 0x10044e00 open 92% schedule: frame align pad, Init dead=3 and layout 0,3,4,5,7,8,1,2~,6 leave mov esi,edx before push edi rather than after
void Tuple::ChangeMbOpToOp(Tuple *t, unsigned long opcode)
{
    SetKind(t, 12);
    t->opcode = MapOpcode(opcode);
    TupleType initial(IntegerType, t->type.bits & 0xfff);
    TupleType type(initial); // Keep the value live across both ChangeLeafType calls.
    t->type = type;
    if (t->src->kind != 1 || !t->src->reg || t->src->reg->kind != 1)
        ChangeLeafType(t->src, type);
    if (t->dst->kind != 1 || !t->dst->reg || t->dst->reg->kind != 1)
        ChangeLeafType(t->dst, type);
}
