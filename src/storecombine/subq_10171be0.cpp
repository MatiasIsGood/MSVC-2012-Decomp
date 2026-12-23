// @ 0x10171be0 open 75%
// Builds the packed memory leaf of an SSA store (storecombine.obj).
struct tagSYM;
struct tagBLOCK;
struct MemFlags {
    unsigned scale : 4;
    unsigned : 4;
    unsigned isVolatile : 1;
};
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
    union { tagBLOCK *block; unsigned operandFlags; };
    int line;
    union { tagSYM *sym; unsigned char size; unsigned pasIndex; };
    union {
        __int64 value;
        struct {
            union { int field_28; tagSYM *reg; tagBLOCK *start; };
            union { int field_2c; tagSYM *indirect; };
        };
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    unsigned char field_4a;
};
static __forceinline MemFlags &Mem(Tuple *t) { return *(MemFlags *)&t->block; }
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
Tuple *__fastcall MakeSym(unsigned long, TupleType, tagSYM *);
Tuple *__fastcall MakeIndir(unsigned long, TupleType, Tuple *, long, Tuple *, tagSYM *, unsigned, unsigned char);
tagSYM *__fastcall ItfNewPAS(tagSYM *, int, unsigned, unsigned char);
Tuple *__fastcall PpSsaCreatePackedMemLeafHelper(Tuple *t, TupleType type)
{
    unsigned size = type.bits & 0xfff;
    if (t->kind != 6) {
        tagSYM *eq = SymMakeEquiv(t->sym, type, size, 0);
        return MakeSym(t->opcode, type, eq);
    }
    Tuple *src = t->src;
    Tuple *srcPrev = src ? src->prev : 0;
    Tuple *dst = t->dst;
    Tuple *dstPrev = dst ? dst->prev : 0;
    tagSYM *pas = ItfNewPAS(t->reg, 0, size, (unsigned char)t->field_3c);
    Tuple *mem = MakeIndir(t->opcode, type, src, t->field_38, dst, t->indirect, (unsigned)pas,
                           (unsigned char)t->field_3c);
    Mem(mem).scale = Mem(t).scale;
    if (mem->src)
        mem->src->prev = srcPrev;
    if (mem->dst)
        mem->dst->prev = dstPrev;
    return mem;
}
