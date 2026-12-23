// TupleType::IsCompatibleWith (tupleType.obj): can one type be used where the other is expected.

class TupleType {
public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    int CanEnreg() const;
    int IsCompatibleWith(TupleType other) const;
    static bool EquivType(const TupleType &, const TupleType &);
};

extern TupleType g_103f3884, g_103f3888, g_103f388c;
extern int tls_index;

struct TupleTls {
    char pad[0x123f4];
    int field_123f4;         // 0x123f4
};
extern __declspec(thread) TupleTls tls_0;

// @ 0x100a2ad0 open 56% structure: the decision tree above the small-kind masks is a guess (no 2005 reference for this function); the original has many more EquivType/CanEnreg/size-compare blocks (541 bytes vs 396) 56%
int TupleType::IsCompatibleWith(TupleType other) const
{
    unsigned a = bits;
    unsigned b = other.bits;
    if (a == b)
        return 1;
    unsigned kindA = (a >> 12) & 0x1f;
    unsigned kindB = (b >> 12) & 0x1f;
    if ((1u << kindA) & 0x1e) {
        if ((1u << kindB) & 0x1e)
            return ((a ^ b) & 0xfff) == 0;
        if (kindA == 6 && tls_0.field_123f4 == 0 && other.CanEnreg())
            return ((a ^ b) & 0xfff) == 0;
        return 0;
    }
    if (kindB == 7) {
        if (kindA == 6 && tls_0.field_123f4 == 0 && other.CanEnreg())
            return ((a ^ b) & 0xfff) == 0;
        return 0;
    }
    if (tls_0.field_123f4 != 0)
        return 0;
    if (kindB == 6 && other.CanEnreg())
        return ((a ^ b) & 0xfff) == 0;
    if (kindA == 7)
        return 0;
    if (TupleType::EquivType(*this, g_103f3884) || TupleType::EquivType(*this, g_103f3888) ||
        TupleType::EquivType(*this, g_103f388c))
        return 1;
    if ((kindA == 0xc || kindA == 0xd || kindA == 0xe) && ((a & 0xfff) > 0x10))
        return 0;
    if (TupleType::EquivType(other, g_103f3884) || TupleType::EquivType(other, g_103f3888) ||
        TupleType::EquivType(other, g_103f388c))
        return 1;
    if ((kindB == 0xc || kindB == 0xd || kindB == 0xe) && ((b & 0xfff) <= 0x10))
        return 1;
    return 0;
}
