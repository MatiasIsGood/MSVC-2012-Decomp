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

// @ 0x1012dec0 open 94% regalloc: the destination pointer spills instead of the two type words; forcing src to ebx only fixes the initial loads.
int WpaRangeCanSkipConvert(Tuple *instr)
{
    Tuple *dst = instr->dst, *src = instr->src;
    if (dst->type.size < src->type.size)
        return 0;
    TupleType result = dst->type, input = src->type;
    if ((result.BaseType() == 5) ^ (input.BaseType() == 5))
        return 0;
    if (((1u << result.BaseType()) & 0x1e) && ((1u << input.BaseType()) & 0x1e) &&
        dst->type.size == src->type.size && result.bits != input.bits)
        return 0;
    return 1;
}
