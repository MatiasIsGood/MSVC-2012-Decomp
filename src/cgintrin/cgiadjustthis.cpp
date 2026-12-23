// Adjusts a this pointer by the displacement that a virtual base table entry gives.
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
    __int64 GetValue() const { return value; }
    static void Remove(Tuple *, int);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *);
};
extern TupleType g_103fa5bc;
extern TupleType g_103fa5c4;
extern TupleType g_103fa614;

unsigned long MapOpcode(unsigned long opcode);
static __forceinline long Low(const __int64 &value)
{
    return *(const long *)&value;
}
// @ 0x10248e20 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align on
Tuple *CgiAdjustThis(Tuple *t)
{
    Tuple *object = t->src;
    Tuple *dst = t->dst;
    Tuple *offset = object->next;
    Tuple *table = offset->next;
    offset->value = table->next->value + offset->GetValue();
    Tuple *entry = Tuple::MakeIndir(0x4fe, g_103fa5c4, 0, Low(table->GetValue()), object, 0, 0, 0xff);
    Tuple::MakeUnary(0x15c, g_103fa614, object, entry, Tuple::InsertBefore, t);
    Tuple *address = Tuple::MakeEa(0x4ff, g_103fa5bc, 0, Low(offset->GetValue()), dst, object);
    Tuple *result = Tuple::MakeUnary(0x114, g_103fa614, dst, address, Tuple::InsertBefore, t);
    t->opcode = MapOpcode(0x4f6);
    Tuple::Remove(t, 0);
    return result;
}
