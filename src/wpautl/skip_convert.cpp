class TupleType {
public:
    union {
        unsigned bits;
        unsigned short size : 12;
    };
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 31; }
};
class Tuple {
public:
    char field_0[0x10];
    TupleType type;
    char field_14[0x1c];
    Tuple *src, *dst;
};

// @ 0x1012dec0 open 98% regalloc: c2 spills both pointers instead of the two type words
int WpaRangeCanSkipConvert(Tuple *instr)
{
    Tuple *src = instr->src, *dst = instr->dst;
    if (dst->type.size < src->type.size)
        return 0;
    unsigned input = src->type.bits, result = dst->type.bits;
    unsigned ibase = (input >> 12) & 31, rbase = (result >> 12) & 31;
    if ((ibase == 5) ^ (rbase == 5))
        return 0;
    if (((1u << ibase) & 0x1e) && ((1u << rbase) & 0x1e) &&
        dst->type.size == src->type.size && result != input)
        return 0;
    return 1;
}
