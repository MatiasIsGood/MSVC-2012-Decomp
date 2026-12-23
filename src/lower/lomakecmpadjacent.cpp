// Moves a compare down to the branch that uses it, with its memory operands loaded first where they are.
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
    tagBLOCK *block;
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
    static void Unlink(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
Tuple *LoMakeTmpVarReg(TupleType type);
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}

unsigned long LoMoveOpcode(TupleType type);
// Loads the source into a new register unless it cannot change between here and the branch.
static __forceinline void LoadSource(Tuple *compare, Tuple *src)
{
    unsigned char kind = src->kind;
    if (In(kind, 6) || kind == 6) {
        TupleType type = src->type;
        Tuple *loaded = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(LoMoveOpcode(type), type, loaded, src, Tuple::InsertBefore, compare);
        Tuple::ReplaceSrc(compare, src, loaded);
    }
}
// @ 0x10044f60 forced 0,9,1,2,4,5,6,8,7,3~
void LoMakeCmpAdjacent(Tuple *branch, Tuple *compare)
{
    if (branch->prev != compare && compare->opcode == 0x53d) {
        LoadSource(compare, compare->src);
        LoadSource(compare, compare->src->next);
        Tuple::Unlink(compare);
        Tuple::InsertBefore(branch, compare);
    }
}
