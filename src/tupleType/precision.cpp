class TupleType {
public:
    union {
        unsigned bits;
        unsigned short size : 12;
    };
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &, const TupleType &);
    unsigned BaseType() const { return (bits >> 12) & 31; }
    int IsInteger() const { return ((unsigned char)(1u << BaseType()) & 0x1e) != 0; }
    int IsLessPreciseThan(TupleType) const;
};

// @ 0x1019ded0 forced 0,2,3,4,5,6,1,8,7; speed off
int TupleType::IsLessPreciseThan(TupleType other) const
{
    if (EquivType(*this, other))
        return 0;
    if (size < other.size || (size == other.size && IsInteger() != other.IsInteger()) ||
        (((1u << BaseType()) & 0x1e) && other.BaseType() == 5))
        return 1;
    return 0;
}
