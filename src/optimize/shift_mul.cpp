class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    TupleType type;
    char field_14[0x14];
    __int64 value;
    Tuple *src;
    static __int64 FixIval(__int64, TupleType);
};
unsigned long MapOpcode(unsigned long);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x101ac070 open 91% frame: shift#1 in ebx and shift#2 in ecx recover the comparison, but the original spills the high word before allshl and loads it before the low word
int OptShlToMul(Tuple *t)
{
    Tuple *count = t->src->next;
    if (t->opcode != 0x530 || count->kind != 7)
        return 0;
    int width = ((unsigned short)t->type.bits & 0xfff) * 8;
    __int64 shift = count->value;
    _ReadWriteBarrier(); // Read the result type again for FixIval.
    __int64 factor = shift < width ? 1ui64 << shift : 0;
    count->value = Tuple::FixIval(factor, t->type);
    count->type = t->type;
    t->opcode = MapOpcode(0x52e);
    return 1;
}
